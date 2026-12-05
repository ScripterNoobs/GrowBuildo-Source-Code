"""Generate Growbuildo.sln + Growbuildo.vcxproj (+ .filters, .user) for Visual Studio.

The project is a Makefile (NMake-style) project: Build/Rebuild/Clean call
tools/vs_build.py, which runs the real GCC 16.2 hybrid build (build.py).
MSVC cannot compile this tree (GCC ABI, original-runtime binding, linker
script), so VS is used as editor + build front-end + debugger launcher.

Configurations:
    Release|x64       build only
    Release-Test|x64  build, then difftest against the original

Re-run after adding/removing source files:
    python -I tools/gen_vsproj.py
"""
import sys
import uuid
from pathlib import Path
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parent.parent
RELEASE_DIR = Path(r"C:\Users\SelahattinGT\Downloads\Growbuildo-windows-x64-release\windows-x64")
NS = uuid.UUID("6f1c2b1e-5a4d-4c3b-9a8e-0b7e1d2c3f40")
PROJ_GUID = str(uuid.uuid5(NS, "Growbuildo.vcxproj")).upper()
SLN_GUID = str(uuid.uuid5(NS, "Growbuildo.sln")).upper()
CPP_TYPE = "8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942"
CONFIGS = ["Release", "Release-Test"]

SYSTEM_INCLUDES = [
    "third_party/sdl2/SDL2-2.32.10-mingw/x86_64-w64-mingw32/include",
    "third_party/boost/boost-1.92.0",
    "third_party/lua/lua-5.4.8/src",
    "third_party/zlib/zlib-1.4",
    "third_party/cjson/cJSON-1.7.10",
    "third_party/enet/zpl-v2.7.3/include",
    "third_party/curl/curl-8.23.0/include",
    "third_party/stb/stb-6b5799bae8",
]
DEFINES = ["NDEBUG", "_WIN32_WINNT=0x0A00", "__MINGW32__", "__MINGW64__", "__GNUC__=16",
           "__x86_64__", "_WIN64", "WIN32_LEAN_AND_MEAN"]


def rel(p: Path) -> str:
    return str(p.relative_to(ROOT)).replace("/", "\\")


def collect():
    groups = {"ClCompile": [], "ClInclude": [], "None": []}
    for p in sorted((ROOT / "src").rglob("*")):
        if p.suffix in (".cpp", ".c"):
            groups["ClCompile"].append(p)
        elif p.suffix in (".hpp", ".h", ".inl"):
            groups["ClInclude"].append(p)
    for p in sorted((ROOT / "include").rglob("*")):
        if p.is_file():
            groups["ClInclude" if p.suffix in (".hpp", ".h", ".inl") else "None"].append(p)
    for p in sorted((ROOT / "tools").glob("*.py")) + [ROOT / "build.py"]:
        groups["None"].append(p)
    for name in ("README.md", "CONVENTIONS.md", "USER-REQUIREMENTS.md", "SABAH-RAPORU.md"):
        if (ROOT / name).exists():
            groups["None"].append(ROOT / name)
    for p in sorted((ROOT / "third_party").glob("*-SWAP.md")):
        groups["None"].append(p)
    for name in ("disabled_hooks.txt", "KNOWN-REGRESSIONS.md", "progress.log"):
        if (ROOT / "work" / name).exists():
            groups["None"].append(ROOT / "work" / name)
    return groups


def cmd(action, test):
    py = sys.executable
    t = " --test" if test else ""
    return f'cd /d "$(ProjectDir)" &amp;&amp; "{escape(py)}" -I tools\\vs_build.py {action}{t}'


def vcxproj(groups):
    inc = ";".join(["$(ProjectDir)include"] + [f"$(ProjectDir){s.replace('/', chr(92))}" for s in SYSTEM_INCLUDES])
    o = ['<?xml version="1.0" encoding="utf-8"?>',
         '<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">',
         '  <ItemGroup Label="ProjectConfigurations">']
    for c in CONFIGS:
        o += [f'    <ProjectConfiguration Include="{c}|x64">',
              f'      <Configuration>{c}</Configuration>', '      <Platform>x64</Platform>',
              '    </ProjectConfiguration>']
    o += ['  </ItemGroup>',
          '  <PropertyGroup Label="Globals">',
          '    <VCProjectVersion>17.0</VCProjectVersion>',
          f'    <ProjectGuid>{{{PROJ_GUID}}}</ProjectGuid>',
          '    <Keyword>MakeFileProj</Keyword>',
          '    <RootNamespace>Growbuildo</RootNamespace>',
          '    <WindowsTargetPlatformVersion>10.0</WindowsTargetPlatformVersion>',
          '  </PropertyGroup>',
          '  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.Default.props" />']
    for c in CONFIGS:
        o += [f'  <PropertyGroup Condition="\'$(Configuration)|$(Platform)\'==\'{c}|x64\'" Label="Configuration">',
              '    <ConfigurationType>Makefile</ConfigurationType>',
              '    <UseDebugLibraries>false</UseDebugLibraries>',
              '    <PlatformToolset>v145</PlatformToolset>',
              '  </PropertyGroup>']
    o += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.props" />',
          '  <ImportGroup Label="ExtensionSettings" />',
          '  <ImportGroup Label="PropertySheets">',
          '    <Import Project="$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props" Condition="exists(\'$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props\')" Label="LocalAppDataPlatform" />',
          '  </ImportGroup>']
    for c in CONFIGS:
        test = c == "Release-Test"
        o += [f'  <PropertyGroup Condition="\'$(Configuration)|$(Platform)\'==\'{c}|x64\'">',
              f'    <NMakeBuildCommandLine>{cmd("build", test)}</NMakeBuildCommandLine>',
              f'    <NMakeReBuildCommandLine>{cmd("rebuild", test)}</NMakeReBuildCommandLine>',
              f'    <NMakeCleanCommandLine>{cmd("clean", False)}</NMakeCleanCommandLine>',
              '    <NMakeOutput>$(ProjectDir)out\\Growbuildo-gb.exe</NMakeOutput>',
              f'    <NMakePreprocessorDefinitions>{";".join(DEFINES)};$(NMakePreprocessorDefinitions)</NMakePreprocessorDefinitions>',
              f'    <NMakeIncludeSearchPath>{inc};$(NMakeIncludeSearchPath)</NMakeIncludeSearchPath>',
              '    <AdditionalOptions>/std:c++20</AdditionalOptions>',
              '    <OutDir>$(ProjectDir)out\\</OutDir>',
              '    <IntDir>$(ProjectDir)out\\vs\\$(Configuration)\\</IntDir>',
              '  </PropertyGroup>']
    for kind in ("ClCompile", "ClInclude", "None"):
        o.append('  <ItemGroup>')
        for p in groups[kind]:
            o.append(f'    <{kind} Include="{escape(rel(p))}" />')
        o.append('  </ItemGroup>')
    o += ['  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />',
          '  <ImportGroup Label="ExtensionTargets" />',
          '</Project>', '']
    return "\n".join(o)


def filt_name(p: Path) -> str:
    parent = p.relative_to(ROOT).parent
    return str(parent).replace("/", "\\") if str(parent) != "." else "docs"


def filters(groups):
    names = set()
    for items in groups.values():
        for p in items:
            f = filt_name(p)
            parts = f.split("\\")
            for i in range(1, len(parts) + 1):
                names.add("\\".join(parts[:i]))
    o = ['<?xml version="1.0" encoding="utf-8"?>',
         '<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">',
         '  <ItemGroup>']
    for n in sorted(names):
        o += [f'    <Filter Include="{escape(n)}">',
              f'      <UniqueIdentifier>{{{str(uuid.uuid5(NS, "filter:" + n)).upper()}}}</UniqueIdentifier>',
              '    </Filter>']
    o.append('  </ItemGroup>')
    for kind in ("ClCompile", "ClInclude", "None"):
        o.append('  <ItemGroup>')
        for p in groups[kind]:
            o += [f'    <{kind} Include="{escape(rel(p))}">',
                  f'      <Filter>{escape(filt_name(p))}</Filter>',
                  f'    </{kind}>']
        o.append('  </ItemGroup>')
    o += ['</Project>', '']
    return "\n".join(o)


def user():
    o = ['<?xml version="1.0" encoding="utf-8"?>',
         '<Project ToolsVersion="Current" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">']
    for c in CONFIGS:
        o += [f'  <PropertyGroup Condition="\'$(Configuration)|$(Platform)\'==\'{c}|x64\'">',
              '    <LocalDebuggerCommand>$(ProjectDir)out\\Growbuildo-gb.exe</LocalDebuggerCommand>',
              f'    <LocalDebuggerWorkingDirectory>{escape(str(RELEASE_DIR))}</LocalDebuggerWorkingDirectory>',
              '    <DebuggerFlavor>WindowsLocalDebugger</DebuggerFlavor>',
              '    <LocalDebuggerDebuggerType>NativeOnly</LocalDebuggerDebuggerType>',
              '  </PropertyGroup>']
    o += ['</Project>', '']
    return "\n".join(o)


def sln():
    lines = ["", "Microsoft Visual Studio Solution File, Format Version 12.00",
             "# Visual Studio Version 18", "VisualStudioVersion = 18.0.0.0",
             "MinimumVisualStudioVersion = 10.0.40219.1",
             f'Project("{{{CPP_TYPE}}}") = "Growbuildo", "Growbuildo.vcxproj", "{{{PROJ_GUID}}}"',
             "EndProject", "Global",
             "\tGlobalSection(SolutionConfigurationPlatforms) = preSolution"]
    for c in CONFIGS:
        lines.append(f"\t\t{c}|x64 = {c}|x64")
    lines += ["\tEndGlobalSection", "\tGlobalSection(ProjectConfigurationPlatforms) = postSolution"]
    for c in CONFIGS:
        lines += [f"\t\t{{{PROJ_GUID}}}.{c}|x64.ActiveCfg = {c}|x64",
                  f"\t\t{{{PROJ_GUID}}}.{c}|x64.Build.0 = {c}|x64"]
    lines += ["\tEndGlobalSection", "\tGlobalSection(SolutionProperties) = preSolution",
              "\t\tHideSolutionNode = FALSE", "\tEndGlobalSection",
              "\tGlobalSection(ExtensibilityGlobals) = postSolution",
              f"\t\tSolutionGuid = {{{SLN_GUID}}}", "\tEndGlobalSection", "EndGlobal", ""]
    return "\r\n".join(lines)


def main():
    g = collect()
    (ROOT / "Growbuildo.vcxproj").write_text(vcxproj(g), encoding="utf-8")
    (ROOT / "Growbuildo.vcxproj.filters").write_text(filters(g), encoding="utf-8")
    up = ROOT / "Growbuildo.vcxproj.user"
    if not up.exists():
        up.write_text(user(), encoding="utf-8")
    (ROOT / "Growbuildo.sln").write_text(sln(), encoding="utf-8-sig", newline="")
    print(f"sources {len(g['ClCompile'])}, headers {len(g['ClInclude'])}, other {len(g['None'])}")


if __name__ == "__main__":
    main()

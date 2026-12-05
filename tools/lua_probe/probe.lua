-- tools/lua_probe/probe.lua - in-process Lua differential probe script.
-- Run by tools/lua_probe/probe.cpp inside the image through the ORIGINAL Lua
-- entry points (lua_newstate, luaL_requiref clone, lua_load + getS, f_call,
-- lua_tolstring).  Build A routes them to the pristine 5.4.8 swap, build B
-- (every Lua hook disabled) runs the original image code; the returned text
-- must be identical.  Only deterministic facts are reported: no pairs() order
-- over string keys (hash seed), no addresses, no time, seeded math.random.
local out = {}
local function emit(...)
  local t = table.pack(...)
  for i = 1, t.n do t[i] = tostring(t[i]) end
  out[#out + 1] = table.concat(t, "\t")
end
local function try(name, f, ...)
  emit(name, pcall(f, ...))
end

-- numbers and formatting
emit("num", 1, 1.0, -0.0, 0.1, 1/3, 1e300 * 1e10, -1e300 * 1e10, 2^53, 2^63,
     math.maxinteger, math.mininteger, math.maxinteger + 1, math.mininteger - 1,
     math.maxinteger + 0.0, 7 // 2, -7 // 2, 7 % -3, -7 % 3, 7.5 % -2, 7 // 0.0,
     -7 // 0.0, 3 / 2, 3 | 5, 3 ~ 5, 1 << 63, 1 << 64, -1 >> 1, 2^-1074)
local z = 0
emit("nan", tostring(0/0), tostring(-(0/z)), string.format("%f", 0/z), 0/z ~= 0/z)
emit("conv", tonumber("0x10"), tonumber("  12  "), tonumber("1e2"), tonumber("0x1p4"),
     tonumber("10", 2), tonumber("zz", 36), tonumber("8", 8), tonumber(""), tonumber("0x"),
     tonumber("1e"), "10" + 5, "3" * "4", "0x10" + 0, 10 .. "", 1.5 .. "", math.tointeger(3.0),
     math.tointeger(3.5), math.tointeger("8"), 3 == 3.0, math.type(1), math.type(1.0), math.type("1"))
emit("cmp", 1 < 1.5, math.maxinteger < 2^63, math.maxinteger + 0.0 == 2^63, "a" < "b", "a\0b" < "a\0c",
     "Z" < "a", "" < "a", math.ult(1, -1), -1 < 1)
emit("fmt", string.format("%d %5.2f %g %e %x %X %o %c %s %%", 42, 3.14159, 1e20, 12345.678, 255, 255, 8, 65, "s"),
     string.format("%q", "a\nb\0c\"\\\r\t\200"), string.format("%q", 1/3), string.format("%q", math.mininteger),
     string.format("%q", 1e100), string.format("%a", 1.0), string.format("%a", -0.1),
     string.format("%10s|%-10s|", "r", "l"), string.format("%.20f", 0.1), string.format("%5.1s|", "abc"),
     string.format("%i", -0), string.format("%.14g", 2^63), string.format("%g", 0/0 == 0/0 and 1 or 2))
try("fmt-err", string.format, "%d", 3.5)
try("fmt-err2", string.format, "%y", 1)
try("fmt-err3", string.format, "%10.123f", 1)
try("fmt-err4", string.format, "%.3a", 1 / 3)

-- math
math.randomseed(42)
local r = {}
for i = 1, 8 do r[#r + 1] = math.random(1, 1000) end
for i = 1, 3 do r[#r + 1] = string.format("%.17g", math.random()) end
r[#r + 1] = math.random(0)
emit("rand", table.concat(r, ","))
math.randomseed(7, 9)
emit("rand2", math.random(100), math.random(-5, 5), math.random(math.mininteger, math.maxinteger))
emit("math", math.floor(-3.5), math.ceil(-3.5), math.floor(2^60), math.abs(math.mininteger), math.fmod(7, -3),
     math.fmod(-7, 3), math.fmod(7.5, 2), math.max(3, 9, 1), math.min(2.5, 1), math.sqrt(2), math.exp(1), math.log(8, 2),
     math.log(100, 10), math.log(2.5), math.sin(1), math.cos(1), math.tan(1), math.asin(0.5), math.acos(0.5),
     math.atan(1, 2), math.deg(math.pi), math.rad(180), math.modf(-3.7), math.modf(1/0), math.huge, -math.huge)
try("fmod0", math.fmod, 1, 0)
try("idiv0", function() return 1 // 0 end)
try("mod0", function() return 1 % 0 end)

-- strings
local s = "Hello, Lua 5.4 world! hello again."
emit("str", #s, s:upper(), s:lower(), s:rep(2, "|"), s:sub(-6, -2), s:sub(0), s:byte(1, 3), string.char(72, 105),
     s:reverse(), ("x"):rep(0), ("ab"):rep(3, ","))
emit("find", s:find("Lua"), s:find("l+"), s:find("%d+%.%d+"), s:find(".", 1, true), s:find("o", -5), s:find(""),
     s:find("", 100), s:match("(%a+), (%a+)"), s:match("()ll()"), s:match("%f[%a]%a+$"))
emit("gsub", s:gsub("o", "0"), s:gsub("%w+", "<%0>", 3), s:gsub("(%w+) (%w+)", "%2 %1"),
     s:gsub("%a+", { Hello = "HI", world = false }), s:gsub("%a+", function(w) if #w > 4 then return w:upper() end end),
     ("abc"):gsub("", "-"), ("THE (quick) fox"):gsub("%((%w+)%)", "<%1>"), ("x = [[a]] y"):gsub("%b[]", "B"))
local g = {}
for k, v in ("a=1, b=22, c=333"):gmatch("(%w+)=(%w+)") do g[#g + 1] = k .. ":" .. v end
for w in ("one two  three"):gmatch("%a+") do g[#g + 1] = w end
for p in ("abc"):gmatch("()") do g[#g + 1] = p end
emit("gmatch", table.concat(g, ","))
try("pat-err", string.find, "abc", "[a")
try("pat-err2", string.gsub, "abc", "(", "")
emit("pack", string.pack("i4", 100):byte(1, -1))
emit("pack2", string.unpack("<i2 >i2 z s1", string.pack("<i2 >i2 z s1", -2, 258, "zs", "len")))
emit("pack3", string.packsize("i4 i8 d !8 i1 Xi8"), string.unpack("j n", string.pack("j n", math.mininteger, 0.5)))
try("pack-err", string.pack, "i17", 1)
emit("strarith", "10" - 3, "2" ^ "3", -"2", "7" // "2", "7" % "4", "1.5" * 2)
try("strarith-err", function() return "a" + 1 end)

-- utf8
local u = "h\u{E9}llo \u{10FFFF}\u{7FF}"
local cps = {}
for p, c in utf8.codes(u) do cps[#cps + 1] = p .. ":" .. c end
emit("utf8", utf8.len(u), utf8.char(72, 0x20AC, 0x10348), utf8.codepoint(u, 1, -1), utf8.offset(u, 3),
     utf8.offset(u, -1), table.concat(cps, ","), utf8.len("\xff"), utf8.charpattern)
try("utf8-err", utf8.codepoint, "\xff")

-- tables
local t = { 5, 3, 8, 1, 9, 2, 7 }
table.sort(t)
local t2 = { "pear", "Apple", "fig", "banana", "cherry" }
table.sort(t2, function(a, b) return a:lower() > b:lower() end)
local big = {}
for i = 1, 200 do big[i] = (i * 7919) % 211 end
table.sort(big)
emit("sort", table.concat(t, ","), table.concat(t2, ","), big[1], big[100], big[200])
table.insert(t, 1, 0); table.insert(t, 99); local rem = table.remove(t, 2)
emit("tab", table.concat(t, ","), rem, #t, table.unpack({ 1, 2, 3 }, 2), table.pack(1, nil, 3).n,
     table.concat(table.move({ 1, 2, 3 }, 1, 3, 2), ","), select("#", nil, nil), select(-1, 1, 2, 3), select(2, "a", "b", "c"))
try("sort-err", table.sort, { 3, 1, 2 }, function(a, b) return true end)
try("concat-err", table.concat, { 1, {}, 3 })
try("insert-err", table.insert, { 1 }, 5, 1)
local h = {}
for i = 1, 100 do h[i * 3] = i end
for i = 1, 50 do h[i * 3] = nil end
local keys = {}
for k in pairs(h) do keys[#keys + 1] = k end
table.sort(keys)
emit("hash", #keys, keys[1], keys[#keys], rawlen({ 1, 2, nil, 4 }), #"abc")
local sk = {}
for _, k in ipairs({ "x", "y", "z", "longer_key_name", "a" }) do sk[k] = #k end
local names = {}
for k, v in pairs(sk) do names[#names + 1] = k .. "=" .. v end
table.sort(names)
emit("strkeys", table.concat(names, ","), next({}), rawequal(sk, sk), rawget(sk, "x"))

-- metatables
local mt = {}
mt.__index = function(_, k) return "idx:" .. tostring(k) end
mt.__newindex = function(tt, k, v) rawset(tt, k, v * 2) end
mt.__call = function(_, a, b) return a + b end
mt.__concat = function(a, b) return "cat" end
mt.__eq = function() return true end
mt.__lt = function() return true end
mt.__le = function() return false end
mt.__len = function() return 42 end
mt.__unm = function() return "neg" end
mt.__tostring = function() return "OBJ" end
mt.__name = "MyType"
local o = setmetatable({}, mt)
local o2 = setmetatable({}, mt)
o.v = 21
emit("meta", o.missing, rawget(o, "v"), o(3, 4), o .. "x", 1 .. o, o == o2, o < o2, o <= o2, #o, -o, tostring(o),
     getmetatable(o) == mt, getmetatable("").__index == string)
local prot = setmetatable({}, { __metatable = "locked" })
emit("meta2", getmetatable(prot))
try("meta-err", setmetatable, prot, {})
try("call-err", function() local x = {}; return x() end)
try("arith-err", function() return {} + 1 end)
try("cmp-err", function() return {} < {} end)
try("cmp-err2", function() return 1 < "2" end)
try("concat-err", function() return "a" .. {} end)

-- errors and debug info used in messages
try("idx-nil", function() local x; return x.y end)
try("idx-global", function() return undefined_global.y end)
try("idx-field", function() local q = {}; return q.a.b end)
try("call-nil", function() undefined_fn() end)
try("upval", function() local u = nil; return (function() return u.k end)() end)
emit("err-table", select(2, pcall(error, { code = 1 })).code)
try("err-level", function() error("lvl2", 2) end)
try("err-nil", error)
try("assert", assert, false, "assert msg")
try("assert2", assert, nil)
try("assert3", assert, 1, 2, 3)
emit("xpcall", xpcall(function() error("boom") end, function(m) return "handled:" .. m end))
emit("xpcall2", xpcall(function(a, b) return a + b end, print, 2, 3))
local depth = 0
local function rec() depth = depth + 1; return rec() + 1 end
local ok, msg = pcall(rec)
emit("stackoverflow", ok, msg, depth > 1000)
emit("tbc", pcall(function()
  local log = {}
  do
    local a <close> = setmetatable({}, { __close = function(_, e) log[#log + 1] = "a:" .. tostring(e) end })
    local b <close> = setmetatable({}, { __close = function(_, e) log[#log + 1] = "b:" .. tostring(e) end })
  end
  local ok2, e2 = pcall(function()
    local c <close> = setmetatable({}, { __close = function(_, e) log[#log + 1] = "c:" .. tostring(e) end })
    error("in-tbc")
  end)
  return table.concat(log, ",") .. "|" .. tostring(e2)
end))
try("const", load, "local x <const> = 1; x = 2")

-- compiler / load
local f, e = load("return 1 +")
emit("load-err", f, e)
emit("load-err2", load("x = = 1", "=mychunk"))
emit("load-err3", load("for i=1 do end", "@file.lua"))
emit("load-err4", load("goto nowhere"))
emit("load-err5", load("local s = 'unfinished"))
emit("load-err6", load(string.rep("(", 300) .. "1" .. string.rep(")", 300)))
emit("load-err7", load("return '\\xZZ'"))
emit("load-err8", load("return 0x"))
local vars = {}
for i = 1, 210 do vars[#vars + 1] = "v" .. i end
emit("load-err9", load("local " .. table.concat(vars, ",")))
local env = { y = 5 }
emit("load-env", load("return y * 2", "c", "t", env)())
local parts = { "return ", "1", "+", "41" }
local pi = 0
emit("load-fn", load(function() pi = pi + 1; return parts[pi] end)())
emit("load-mode", load("return 1", "c", "b"))
local function addN(n) return function(x) return x + n end end
local dumped = string.dump(function(a, b) local c = a * b; for i = 1, 3 do c = c + i end; return c, "s", 1.5, nil end)
emit("dump", #dumped, load(dumped, "d", "b")(6, 7))
local dumped2 = string.dump(load("local t = {1,2,3}; return #t, 'k'"), true)
emit("dump2", #dumped2, load(dumped2)())
emit("dump-trunc", load(dumped:sub(1, 20), "t", "b"))
emit("closure", addN(3)(4), addN(10)(-1))
local acc = {}
for i = 1, 3 do acc[i] = function() return i end end
emit("upvals", acc[1](), acc[2](), acc[3]())
local co = {}
for i = 10, 1, -3 do co[#co + 1] = i end
for x = 1.0, 2.0, 0.25 do co[#co + 1] = x end
for i = math.maxinteger - 2, math.maxinteger do co[#co + 1] = i end
for i = 1, 0 do co[#co + 1] = "never" end
emit("for", table.concat(co, ","))
try("for-err", function() for i = 1, 10, 0 do end end)
try("for-err2", function() for i = "a", 2 do end end)
do
  local n = 0
  ::top::
  n = n + 1
  if n < 5 then goto top end
  emit("goto", n)
end
local function va(...) return select("#", ...), ... end
emit("varargs", va(nil, nil), va(), (va(1, 2, 3)))
local i64 = 0
for i = 1, 70 do i64 = i64 * 2 + 1 end
emit("wrap", i64, math.maxinteger * 2, math.mininteger // -1, math.mininteger % -1)

-- GC: finalizers, weak tables, modes, determinism of the allocator trace
local fin = {}
do
  for i = 1, 5 do setmetatable({}, { __gc = function() fin[#fin + 1] = i end }) end
end
collectgarbage()
collectgarbage()
table.sort(fin)
emit("gc-fin", table.concat(fin, ","))
local weak = setmetatable({}, { __mode = "k" })
weak[{}] = 1
local strong = {}
weak[strong] = 2
collectgarbage()
local wn = 0
for _ in pairs(weak) do wn = wn + 1 end
emit("weak", wn)
local wv = setmetatable({ {}, "keep", 3 }, { __mode = "v" })
collectgarbage()
emit("weakv", wv[1], wv[2], wv[3])
emit("gc-modes", collectgarbage("isrunning"), collectgarbage("generational"), collectgarbage("incremental"),
     collectgarbage("step", 0) ~= nil, type(collectgarbage("count")))
collectgarbage("stop")
emit("gc-stop", collectgarbage("isrunning"))
collectgarbage("restart")
emit("warn", pcall(warn, "@on"), pcall(warn))
local junk = {}
for i = 1, 2000 do junk[i] = { i, tostring(i), { i } } end
junk = nil
collectgarbage()
emit("gc-count", string.format("%.3f", collectgarbage("count")))

-- integer/string cache, long strings, string interning
local long = string.rep("abcdefghij", 10000)
emit("long", #long, long:sub(99995, 100000), select(2, long:gsub("j", "")), long == string.rep("abcdefghij", 10000))
emit("misc", type(print), type(nil), tostring(nil), tostring(true), tostring(-0.0), tostring(1e15), tostring(1e16),
     tostring(123456789012), 0x7fffffffffffffff, 0xffffffffffffffff, 0x1p-2, 1e308 * 10 == math.huge,
     string.format("%.14g", 100 / 3), rawequal(arg, nil))

-- keep the transported text ASCII: escape control and non-ASCII bytes
return (table.concat(out, "\n"):gsub("[%z\1-\8\11-\31\127-\255]", function(c)
  return string.format("\\x%02X", c:byte())
end))

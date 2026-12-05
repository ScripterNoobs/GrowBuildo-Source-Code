# Growbuildo — C++ kaynak (özel depo)

Growbuildo.exe istemcisinin C++'a yeniden yapılmış kaynak ağacı. Çevrilen fonksiyonlar
GCC 16.2 ile derlenir ve orijinal görüntünün üzerine bağlanır (hibrit build). Henüz
çevrilmemiş fonksiyonlar orijinal makine koduyla çalışmaya devam eder.

> Bu depo **özeldir**. İçeriği orijinal programdan türetilmiştir; yayın hakkı olmadan
> herkese açık hale getirilmemelidir.

## Durum

| | |
|---|---|
| Görüntüdeki fonksiyon | 19.794 |
| C++ ile çalışan (aktif hook) | 12.788 |
| Devre dışı hook | 19 (`work/disabled_hooks.txt`) |
| Çevrimdışı fark testi | 132/132 (orijinalle aynı davranış) |

Kütüphaneler resmi kaynaklarından derlenir: Lua 5.4.8, zlib 1.4, cJSON 1.7.10,
libcurl 8.23.0 (Schannel), stb_vorbis v1.22. ENet, Growbuildo'ya özel değiştirilmiş bir
zpl-c/enet çatalı olduğu için orijinal kodla çalışır. Boost ve CRT/libstdc++ orijinaldir.

## Gereksinimler

- Windows 10/11 x64
- WinLibs **GCC 16.2.0** UCRT posix SEH + binutils 2.47
  (`build.py` içindeki `TC` yolu: `gb-toolchain/wl162r3/mingw64/bin`)
- Python 3.11+
- Visual Studio 2026 (isteğe bağlı; v145 araç seti, yalnızca editör/derleme ön yüzü olarak)
- Orijinal Growbuildo sürüm klasörü ve onun `rebuild-asm` projesi: taban görüntü
  (`out/base.exe`) bundan üretilir. Yol `build.py` içinde `RELEASE` sabitindedir;
  kendi makinenize göre düzenleyin. Orijinal exe bu depoda **yoktur**.

## Derleme

Komut satırı:

```
python -I build.py                  # -> out/Growbuildo-gb.exe, out/hooks.json
python -I build.py --check src/gt/ui/<dosya>.cpp   # tek dosya kontrolü
```

Visual Studio: `Growbuildo.sln` dosyasını açın, **Build** (Ctrl+Shift+B).

- `Release|x64` — yalnızca derler
- `Release-Test|x64` — derler, ardından fark testini çalıştırır

Proje bir Makefile projesidir; derlemeyi MSVC değil GCC yapar
(`tools/vs_build.py` → `build.py`). GCC hataları Error List'e düşer.
Yeni kaynak dosyası ekledikten sonra projeyi yenileyin:

```
python -I tools/gen_vsproj.py
```

## Test

```
python -I -B tools/difftest.py                  # aday vs orijinal, çevrimdışı sandbox
python -I -B tools/difftest.py --fresh-baseline # orijinali yeniden çalıştırarak
python -I -B tools/bisect_hooks.py              # testi bozan hook'u bul
```

Testler ağsız bir AppContainer sandbox'ında, yazılım OpenGL ile çalışır.

## Dizin yapısı

| Yol | İçerik |
|---|---|
| `src/gt/<alan>/` | Uygulama kodu (ui, world, avatar, inventory, login, store, …) |
| `src/proton/` | Proton SDK motor kodu |
| `src/thirdparty_glue/` | Kütüphane takasları: resmi kaynağı derleyen birimler + hook kayıtları |
| `include/gb/` | `hook.hpp` (`GB_HOOK`), `orig.hpp` (orijinal sembollere erişim), `libswap.h` (takas bayrakları) |
| `third_party/` | Resmi kütüphane kaynakları (`LOCK.json`: sürüm, URL, sha256) ve fonksiyon eşleme tabloları |
| `patches/` | Kütüphanelere Growbuildo'ya özgü değişiklikler |
| `tools/` | `difftest.py`, `bisect_hooks.py`, `gbpe.py` (PE yamalayıcı), `sigmatch.py`, `vs_build.py`, `gen_vsproj.py` |
| `work/` | Derlemenin kullandığı tablolar: devre dışı hook'lar, çalışma zamanı sembolleri, import thunk'ları |

## Nasıl çalışır

1. `out/base.exe`: orijinalle bayt bayt aynı taban görüntü (rebuild-asm'den).
2. `src/**` derlenir; her `GB_HOOK(va)` bir orijinal fonksiyonun yerini alır.
3. Bağlama `-nostdlib` ile orijinal sembollere karşı yapılır: heap, istisna çalışma zamanı,
   CRT ve iostream orijinal örnekleri paylaşır.
4. PE yamalayıcı yeni bölümleri (`.gbtext/.gbrdata/.gbdata/.gbmeta`) ekler, her hook'lu
   girişe `jmp` yazar, istisna ve relocation tablolarını birleştirir.
5. Bir hook'u geri almak için VA'sını `work/disabled_hooks.txt` dosyasına ekleyin.

## Sıradaki işler

- Ertelenen ~1.300 büyük fonksiyonun çevirisi
- 19 devre dışı hook'un ve `verify-client-lua` regresyonunun düzeltilmesi
- Taban görüntü olmadan, SDL2 2.32.10 + OpenGL + Proton ile tamamen C++ derleme

# rombie-engines

The source of the engines that [Rombie](https://rombie.brocodetech.com), Bro Code Technologies' browser game
library, builds from open-source projects and serves to its players. Each upstream project is a git submodule
pinned to the exact commit used, beside the build script and any patches, so every file Rombie serves can be
rebuilt from here. Each release attaches a full-source archive that includes the submodules.

## Folders

| Folder | What it builds | Upstream (submodule, commit) | License | Files in Rombie |
| --- | --- | --- | --- | --- |
| `snes/` | RetroArch for Emscripten with Beetle Supafaust, Rombie's SNES emulator | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `supafaust`: [libretro/supafaust](https://github.com/libretro/supafaust) `642d1d1b6684aa7e306a02a89885f3f5456a5157` | GPL-3.0-or-later (RetroArch) with GPL-2.0-or-later (Supafaust) | `public/cores/mednafen_supafaust_libretro.js`, `.wasm` |
| `mgba-link/` | mGBA for Rombie's Link Cable engine (two-player link play for Game Boy Color and Game Boy Advance) | `mgba`: [thenick775/mgba](https://github.com/thenick775/mgba) `e974b288bd7e5cfc7c7b96f8b4d32b673ddfb68c` (branch `feature/wasm`) | MPL-2.0 | `public/link-cable/mgba-link.js`, `.wasm` |
| `netplay/` | Rombie's netplay engine: a libretro frontend of Rombie's own, run in a Web Worker, built with one core per file (NES, SNES, PS1, Master System and the Game Gear's two-console link, Genesis and Sega CD, Atari 2600, Atari 7800, and the Atari Lynx with up to eight Lynxes on one ComLynx cable) | `fceumm`: [libretro/libretro-fceumm](https://github.com/libretro/libretro-fceumm) `5cd4a43e16a7f3cd35628d481c347a0a98cfdfa2` · `supafaust`: [libretro/supafaust](https://github.com/libretro/supafaust) `642d1d1b6684aa7e306a02a89885f3f5456a5157` · `pcsx_rearmed`: [libretro/pcsx_rearmed](https://github.com/libretro/pcsx_rearmed) `228c14e10e9a8fae0ead8adf30daad2cdd8655b9` · `gearsystem`: [drhelius/Gearsystem](https://github.com/drhelius/Gearsystem) `517ddaaafbab1af7a312c2b6b6f6043275f58500` (3.9.22) · `emu2413`: [digital-sound-antiques/emu2413](https://github.com/digital-sound-antiques/emu2413) `2e4f6f9752f43cc33572c6636ca31a647600732c` (1.6.2) · `clownmdemu-libretro`: [Clownacy/clownmdemu-libretro](https://github.com/Clownacy/clownmdemu-libretro) `f8395036544d806ebc68fd110a5621c49991a91d` (v1.6.12), with its own submodules · `stella`: [stella-emu/stella](https://github.com/stella-emu/stella) `c4016ea4891cb0f90979cb35182214af4c1cb4e7` (7.0c), with `patches/stella.patch` · `prosystem-libretro`: [libretro/prosystem-libretro](https://github.com/libretro/prosystem-libretro) `8a88014287c7a01cd568067e5a557d0a2b2a051f` (1.3e), with `patches/prosystem.patch` · `libretro-handy`: [libretro/libretro-handy](https://github.com/libretro/libretro-handy) `bc55d462f0b2d6b073ea93dc552ebd73cec60fd1` (0.97), with `patches/handy.patch` | GPL-2.0-or-later (fceumm, Supafaust, pcsx_rearmed, Stella, ProSystem and the engine's own files), GPL-3.0-or-later (Gearsystem, combined with the engine's files under version 3) with MIT (emu2413), AGPL-3.0-or-later (ClownMDEmu, combined with them under version 3), zlib (Handy and its patch) | `public/netplay/fceumm.js`, `.wasm`, `supafaust.js`, `.wasm`, `pcsx_rearmed.js`, `.wasm`, `gearsystem.js`, `.wasm`, `clownmdemu.js`, `.wasm`, `stella.js`, `.wasm`, `prosystem.js`, `.wasm`, `handy.js`, `.wasm` |
| `clownmdemu/` | RetroArch for Emscripten with ClownMDEmu, Rombie's Sega Genesis and Sega CD emulator, with a patch of Rombie's that puts the pads' and multitap adapters' state into a saved state | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `clownmdemu-libretro`: [Clownacy/clownmdemu-libretro](https://github.com/Clownacy/clownmdemu-libretro) `f8395036544d806ebc68fd110a5621c49991a91d` (v1.6.12), with its own submodules | GPL-3.0-or-later (RetroArch) with AGPL-3.0-or-later (ClownMDEmu) | `public/cores/ClownMDEmu_libretro.js`, `.wasm` |
| `gearsystem/` | RetroArch for Emscripten with Gearsystem, Rombie's Sega Master System and Game Gear emulator, built without the one file of Gearsystem's that comes from Genesis Plus GX (its YM2413 FM chip), which Rombie's copy replaces with Okazaki's emu2413 | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `Gearsystem`: [drhelius/Gearsystem](https://github.com/drhelius/Gearsystem) `517ddaaafbab1af7a312c2b6b6f6043275f58500` (3.9.22) · `emu2413`: [digital-sound-antiques/emu2413](https://github.com/digital-sound-antiques/emu2413) `2e4f6f9752f43cc33572c6636ca31a647600732c` (1.6.2) | GPL-3.0-or-later (RetroArch, Gearsystem and this repo's replacement files) with MIT (emu2413) | `public/cores/gearsystem_libretro.js`, `.wasm` |
| `stella/` | RetroArch for Emscripten with Stella, Rombie's Atari 2600 emulator, with a patch of Rombie's that leaves out the code Stella took from z26, lets it build and run in the browser, brings over two input features of Stella's later libretro port, has a saved state bring the paddles and the driving controller back where they were, and keeps the picture right after a new controller starts the game again | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `stella`: [stella-emu/stella](https://github.com/stella-emu/stella) `c4016ea4891cb0f90979cb35182214af4c1cb4e7` (7.0c) | GPL-3.0-or-later (RetroArch) with GPL-2.0-or-later (Stella) | `public/cores/stella_libretro.js`, `.wasm` |
| `prosystem/` | RetroArch for Emscripten with ProSystem, Rombie's Atari 7800 emulator, built without a patch | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `prosystem-libretro`: [libretro/prosystem-libretro](https://github.com/libretro/prosystem-libretro) `8a88014287c7a01cd568067e5a557d0a2b2a051f` (1.3e) | GPL-3.0-or-later (RetroArch) with GPL-2.0-or-later (ProSystem) | `public/cores/prosystem_libretro.js`, `.wasm` |
| `handy/` | RetroArch for Emscripten with Handy, Rombie's Atari Lynx emulator, with a patch of Rombie's that leaves out the loader decryption of Handy's emulated boot ROM (a file that states no license), so a cart starts only with the player's own `lynxboot.img` | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `libretro-handy`: [libretro/libretro-handy](https://github.com/libretro/libretro-handy) `bc55d462f0b2d6b073ea93dc552ebd73cec60fd1` (0.97) | GPL-3.0-or-later (RetroArch) with zlib (Handy) | `public/cores/handy_libretro.js`, `.wasm` |
| `atari800/` | RetroArch for Emscripten with Atari800, Rombie's Atari 5200 and Atari 8-bit computer emulator, through a libretro port of Rombie's own (`port/`), built on Atari800's headless library and leaving out libretro-atari800's own port, whose files carry a non-commercial license or state none | `RetroArch`: [libretro/RetroArch](https://github.com/libretro/RetroArch) `a609b709eb9b5d9a7af89dbf40dd5c673280e636` ("Bump to version 1.22.2") · `libretro-atari800`: [libretro/libretro-atari800](https://github.com/libretro/libretro-atari800) `05debffb99f6c6dd51ba5206c08614bcda280762` (`master` of 2026-12-13, Atari800 7.3.0; the repo has no tags), of which only `atari800/` is built | GPL-3.0-or-later (RetroArch) with GPL-2.0-or-later (Atari800 and the port) | `public/cores/atari800_libretro.js`, `.wasm` |

Every RetroArch submodule pins `a609b709`, RetroArch's "Bump to version 1.22.2" commit of 2025-11-17. RetroArch's
`v1.22.2` tag is a lightweight tag on a later commit, `69a4f0ea1e8aaf442ae4858f2e7f2b31a1776576`, so these builds are
from the version bump, not from the tag.

`netplay/`'s own README describes the engine, its messages and its checks.

## Which Rombie release used what

| Rombie | `snes/` | `mgba-link/` | `netplay/` | `clownmdemu/` | `gearsystem/` | `stella/` | `prosystem/` | `handy/` | `atari800/` |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 2026.0.9 | `rombie-snes-engine-2026.0.0` | `rombie-link-cable-engine-2026.0.0` | `rombie-netplay-engine-2026.0.1` | none | none | none | none | none | none |
| 2026.0.8 | `rombie-snes-engine-2026.0.0` | `rombie-link-cable-engine-2026.0.0` | `rombie-netplay-engine-2026.0.0` | none | none | none | none | none | none |
| 2026.0.7 | `rombie-snes-engine-2026.0.0` | `rombie-link-cable-engine-2026.0.0` | none | none | none | none | none | none | none |
| 2026.0.0 to 2026.0.6 | none (SNES ran snes9x from jsDelivr) | `rombie-link-cable-engine-2026.0.0` (the same files) | none | none | none | none | none | none | none |

## The files and their SHA-256

`rombie-snes-engine-2026.0.0`:

```
f2d072805fd51de3fd2115e2d0036df99ae5567805b884ed222ad086690c370a  mednafen_supafaust_libretro.wasm
df3497e4fbf0fe148cec20abd42821fdc1aeb98da4c278bfb60036b1f4e23032  mednafen_supafaust_libretro.js
```

`rombie-handy-engine-2026.0.1` (the same files as 2026.0.0, whose source archive still held `lynx/lynxdec.cpp`):

```
90077fd5f0132a560cb0783ca4721830f14c462b65bb7cda60a82a9574b88cb9  handy_libretro.js
0a870be6d4f7a019752a019c7f99e9aa69d4540188bc97153ccc119c69ea9808  handy_libretro.wasm
```

`rombie-atari800-engine-2026.0.0` (to be released from this build):

```
842724defd27da2b08c9bf09ab8c20ba9a1bbb7c9b76901e0c22f2ccbdae29ce  atari800_libretro.js
e4ec76db36b61d64529fa9f8d500b16dcbd32cb6588cd0dc1b4fc6cbe472426e  atari800_libretro.wasm
```

`rombie-prosystem-engine-2026.0.0`:

```
4044e76c054088ff12ee3095ba4405595070464c5b8231ee65dbc36bb3bfb121  prosystem_libretro.js
0f068a3a69ee000843037e38075c5f37a4680057c405258aa4d622aeec9506c7  prosystem_libretro.wasm
```

`rombie-stella-engine-2026.0.1` (a saved state brings the paddles and the driving controller back, and the picture stays right after the controller changes):

```
f8feb1cb30053254f5e36cffd8a8f7e0041d3aaca4d59ed0f278ea1689ec5a84  stella_libretro.js
76ac718ef058f66aefc8e961133433563a98b9a3e46a18fd67584a7b653afe7a  stella_libretro.wasm
```

`rombie-stella-engine-2026.0.0`:

```
58184823a7496e0c90f7f89af91aacc63eb1aab535cedd235f828c433ab48f78  stella_libretro.js
7d1ca26f26ad6cb7b82daed3c89820e1e8a9566246ea5e61aebb76c0c69b95c8  stella_libretro.wasm
```

`rombie-gearsystem-engine-2026.0.0`:

```
b0872cb32396675eefad5d4917e33247319e1f1f44ae4f1a787cface4e9fe6c8  gearsystem_libretro.js
a037b6950ceeb6edeb1b2bedbac8057ab9bce94727534d257baa68402423107d  gearsystem_libretro.wasm
```

`rombie-clownmdemu-engine-2026.0.1`:

```
a8f0a858a30e2b7fd13d439b922f1f0eeff412b32249321134ba201d4146f6ba  ClownMDEmu_libretro.js
652885e3e9d39c233c27122389bb797278a6fcd5008fa4f8766da209ddee4ba9  ClownMDEmu_libretro.wasm
```

`rombie-clownmdemu-engine-2026.0.0`:

```
a8f0a858a30e2b7fd13d439b922f1f0eeff412b32249321134ba201d4146f6ba  ClownMDEmu_libretro.js
9844924a793d705542e440d96cdd0241631016a74cb9c172de8bd3ebc8a9197f  ClownMDEmu_libretro.wasm
```

`rombie-link-cable-engine-2026.0.0`:

```
3a32363c3b1acb36939b03ca54bdc6cb64f08786fa8c4c0f07d5749d6d5e20f6  mgba-link.wasm
0247b5c54c732eb1577a0f365e3721b2c6d7c21fd7b187fbba0d438e83352cbe  mgba-link.js
```

`rombie-netplay-engine-2026.1.0` (the frontend takes eight ports, the ClownMDEmu and Supafaust patches changed, and
Handy for the Lynx link added; every file differs from 2026.0.3's):

```
dafac4575e6da0af6b217ce47a3dd3efa0fe5b575e9510af2cdb7280049f03e8  fceumm.js
a50c6237915702a5f6e0c348809307712f27ccfe8b2632a4ef80b8c960fbab75  fceumm.wasm
a65bcfb946a1a8cd706c81409afb10b23621ca1baae2e1e0eb2522572413c5ef  supafaust.js
6d1a5bc3702ce53ce0542520f1477f382fedc4ea223b76dd284a84cb7e58f481  supafaust.wasm
690a4e9042eaba931ddf7daedde300e1250f0419f1df05df39fa20d73531c11d  pcsx_rearmed.js
1ec774011514796a8bbebf7a5afff9c668775a6c9b28a95745558fad8457aea7  pcsx_rearmed.wasm
73e6edfa50d2907efd25942fdb95303b4e5f4b1b1f6a6290a78eca9ef04de27b  gearsystem.js
25cbe3520ead0c078285979e58884e6a32651e0596d63e6dd6be447545e06ca3  gearsystem.wasm
76b6be23db3bad586c78d86b55eee7b0fcbf2f5f9b4baacbfe1c5190b138cab3  clownmdemu.js
ed4cac499c5a7211cad43a01856fa7c3ddd3441d5efaec01828f2171f5b6d137  clownmdemu.wasm
067bb9306e0567a18f93eb6381fdabaa20d8d89a5030232d2598bbc4418873b8  stella.js
85c8b67afba40388e77c18c7bcc1c72b1687e57712f857edf7e0e8cbce9c0ecc  stella.wasm
5fa3780696bcc122bc9445a547853b944eeec684be1175fc7924442b87ab186f  prosystem.js
fdf2dd3eacb94bec2704c5b879363385e1334fa2eeb41fb8a43937e5d3ba2e20  prosystem.wasm
e9579bd283cd10b412f85e11fbcf5ec8d7a1d8dc83eea6cad5e41cc8924159ba  handy.js
9215a5fc8633157ffb740748a3f7c6482c4b8de37c56c7e3f5800f331980f125  handy.wasm
```

`rombie-netplay-engine-2026.0.3` (Stella for the 2600 and ProSystem for the 7800 added; the other ten files are 2026.0.2's):

```
545e20e338ed01412fb8e3b703cc1de81b866d32a97157e272dbfc7dec61ba71  fceumm.js
bc2504d91319f3057bd3886f5212f40f6becb82d8d7e772b9b11f09dee5b102a  fceumm.wasm
a971620743731fd1ff651757e05c7af8c2cac5530e47f0dc6b9b2e95f42d3a19  supafaust.js
60a4fa88228e8cf05619a74739acd98b8e11d31b5a1d1513a63e74317930f78e  supafaust.wasm
ea8c7f349ea04a97171bb2990406b04105424a8b053f94f35a07064c6e40cd79  pcsx_rearmed.js
cda5d2e20ff15aea4ac6b60069306af4c230a30dff5b165ebacb7cdb5bfc63f4  pcsx_rearmed.wasm
cc1ffcfc79531957a3a3daaa338dee677efaff02eaa538ad0c4330615bd80b7d  gearsystem.js
b39f56229acb6c45baa91173e176a2c2316fe53ef8bfd6b86a1b53d8688d5608  gearsystem.wasm
d838fec78e3309b2ac92acea7060e11b2d9d4447c625b0c31ee55bf7bf37ffed  clownmdemu.js
404bb448906c9d9d0947a2047350b8453ec41536ab2d83c49ce9a1d04d1d2c98  clownmdemu.wasm
06bc91a7fda9dfc6ca31dc548c78e1a02798c6ec951563eca5b152e3aa6128a6  stella.js
e5492fd261a96b7dd1b7e8b0483054e5dc0bc935d01fd1a43d97a4be77b52203  stella.wasm
6a9f395fd7ee4cb28c3ca9c3d26137714a7c62d57a63f2b3e18f92de88169e0c  prosystem.js
76a2e45157948b07ef767ae02fb9394951baeee01b2b87ccb977ef0987cd8d4b  prosystem.wasm
```

`rombie-netplay-engine-2026.0.2`:

```
545e20e338ed01412fb8e3b703cc1de81b866d32a97157e272dbfc7dec61ba71  fceumm.js
bc2504d91319f3057bd3886f5212f40f6becb82d8d7e772b9b11f09dee5b102a  fceumm.wasm
a971620743731fd1ff651757e05c7af8c2cac5530e47f0dc6b9b2e95f42d3a19  supafaust.js
60a4fa88228e8cf05619a74739acd98b8e11d31b5a1d1513a63e74317930f78e  supafaust.wasm
ea8c7f349ea04a97171bb2990406b04105424a8b053f94f35a07064c6e40cd79  pcsx_rearmed.js
cda5d2e20ff15aea4ac6b60069306af4c230a30dff5b165ebacb7cdb5bfc63f4  pcsx_rearmed.wasm
cc1ffcfc79531957a3a3daaa338dee677efaff02eaa538ad0c4330615bd80b7d  gearsystem.js
b39f56229acb6c45baa91173e176a2c2316fe53ef8bfd6b86a1b53d8688d5608  gearsystem.wasm
d838fec78e3309b2ac92acea7060e11b2d9d4447c625b0c31ee55bf7bf37ffed  clownmdemu.js
404bb448906c9d9d0947a2047350b8453ec41536ab2d83c49ce9a1d04d1d2c98  clownmdemu.wasm
```

`rombie-netplay-engine-2026.0.1`:

```
f9b250663b1fac337cc5706865232d66fa7b5c8ec0ac18013ce1e92ed7fa0c3a  fceumm.js
4db3f049d9349e2ad561f6ec0948957acde99631826153399416f53575ae4043  fceumm.wasm
fd099696e526627b276629466e68b6731fc53b0f9211153a8f48817d63798224  supafaust.js
869afb71dc6883c70bcba6575d2ef34768afdcea15be47770528b364a5c3473e  supafaust.wasm
15bac9a448087418c250ff8897da8d6c0075417e8519e938ffaeb16f2a19fe37  pcsx_rearmed.js
59dbc9d7d65246eb1917ebfcef18c89b4db6deff055b085f15e6118249aa7439  pcsx_rearmed.wasm
```

`rombie-netplay-engine-2026.0.0`:

```
a880bff0e28a3ffe31b20af67e62b49bae197ed1fbf7aef77df6a2113082d9cb  fceumm.js
e9ff8cf9b393c8c6842f5c1542da0887844e41c1e3ee72a3df038b49af2a2131  fceumm.wasm
488644f2db259372cd89ce26fa5452721f71c4a2f9913c6b237375b5ea98134d  supafaust.js
56d5d486a5f6e7aaceb2b6276f0c4b5054e58cbba2fa92a2cd65633f3053ec09  supafaust.wasm
```

## Building

Every build runs in Docker, from the repo root, with the submodules checked out
(`git submodule update --init`).

**SNES**

```sh
docker build -t rombie-snes snes
docker run --rm -v "${PWD}:/repo" rombie-snes sh /repo/snes/build.sh
```

The output lands in `snes/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte. The build
follows libretro's own recipe (the core with `platform=emscripten`, linked by RetroArch's `Makefile.emscripten`) in
Emscripten 3.1.46, with:

- `patches/mednafen_supafaust.patch`: on Emscripten, no thread affinity or `sem_timedwait`, and the single-threaded
  renderer, since RetroArch's web build has no threads;
- C++ exceptions as WebAssembly exceptions (`-fwasm-exceptions`) in the core and in RetroArch, since Mednafen throws
  and catches in ordinary control flow;
- RetroArch without 7-Zip support (`HAVE_7ZIP=0`), since Rombie only hands it `.sfc` and `.smc` files.

**Sega Genesis and Sega CD (ClownMDEmu)**

```sh
git submodule update --init clownmdemu/RetroArch clownmdemu/clownmdemu-libretro
git -C clownmdemu/clownmdemu-libretro submodule update --init --recursive
docker build -t rombie-clownmdemu clownmdemu
docker run --rm -v "${PWD}:/repo" rombie-clownmdemu sh /repo/clownmdemu/build.sh
```

The second command is needed because ClownMDEmu's own repo nests its libraries (its emulation core, the CD reader
and libchdr, and libretro-common) several levels deep; `make-source-archive.sh` includes all of them. The output
lands in `clownmdemu/out/` with its `SHA256SUMS`, and matches the latest release's hashes above byte for byte (a second
run gave the same files). The build follows libretro's own recipe (the core with `platform=emscripten`, linked by
RetroArch's `Makefile.emscripten`) in the same Emscripten 3.1.46 image as `snes/`, with:

- `patches/clownmdemu.patch` (from 2026.0.1): a saved state also holds the pads' and multitap adapters' own state
  (`ControllerManager_State`: a six-button pad's strobe count, the EA 4 Way Play's selected pad, the Sega Team
  Player's handshake), which upstream leaves out, so a loaded state reads the pads as the saved one would. Netplay's
  rollback needs it, and so does a save state loaded in a game played with an adapter. The patch changes the size of a
  state, so 2026.0.0's states do not load in 2026.0.1. Since 2026-11-17 it also numbers the Sega Team Player's pads
  by port, so the second Team Player's are players 5 to 8 rather than players 1 to 4 again (a build from before then
  lacks it; the state's size is unchanged). Everything else is built as ClownMDEmu's repo has it at the
  pinned commit;
- the output named `ClownMDEmu`, the core's own library name (`LIBRETRO=ClownMDEmu`), so that RetroArch's save and
  save-state folders (named for the library) are the ones Nostalgist looks in when Rombie gives it the same name;
- RetroArch without 7-Zip support (`HAVE_7ZIP=0`), since Rombie only hands it a game's own `.md`, `.gen`, `.bin`,
  `.cue`, `.iso` or `.chd` files.

The core has its own Mega CD boot ROM (`mega-cd-boot-rom.c`, built from
[kirisamemofo/clownmdemu-mcd-boot](https://github.com/kirisamemofo/clownmdemu-mcd-boot), 0BSD), so Sega CD discs need
no BIOS file.

**Sega Master System and Game Gear (Gearsystem)**

```sh
git submodule update --init gearsystem/RetroArch gearsystem/Gearsystem gearsystem/emu2413
docker build -t rombie-gearsystem gearsystem
docker run --rm -v "${PWD}:/repo" rombie-gearsystem sh /repo/gearsystem/build.sh
```

The output lands in `gearsystem/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte (a second run gave
the same files). The build follows libretro's own recipe (the core with `platform=emscripten`, linked by RetroArch's
`Makefile.emscripten`) in the same Emscripten 3.1.46 image as `snes/`, with:

- one file of Gearsystem's replaced: `src/audio/emu2413/emu2413.c` and `.h` are Genesis Plus GX's `ym2413.c` (Jarek
  Burczynski's YM2413, modified by Eke-Eke) carried across, and Genesis Plus GX's license says its code "may not be sold, nor
  may [it] be used in a commercial product or activity". `overlay/src/audio/emu2413/emu2413.c` and `.h` take its place,
  presenting the same functions `YM2413.cpp` calls over Mitsutaka Okazaki's emu2413 (MIT, the `emu2413/` submodule),
  and `build.sh` copies them in. Gearsystem's `YM2413.cpp` and everything else are used as they are;
- the replacement's output scaled by two, which matched the replaced file's level on a one-note test ROM (peak 0.0876
  against 0.0438 unscaled; `GEARSYSTEM_STOCK=1` builds Gearsystem as it is, into `gearsystem/out-stock/`, for that
  comparison; it is never served);
- RetroArch without 7-Zip support (`HAVE_7ZIP=0`), since Rombie only hands it a game's own `.sms` or `.gg` file.

Save states carry the chip's state: emu2413's own state holds pointers into itself, so `emu2413.c` hands Gearsystem a
copy and applies what Gearsystem writes back to it (through emu2413's `OPLL_load_state`) before the chip is next used.

**Atari 2600 (Stella)**

```sh
git submodule update --init stella/RetroArch stella/stella
docker build -t rombie-stella stella
docker run --rm -v "${PWD}:/repo" rombie-stella sh /repo/stella/build.sh
```

The output lands in `stella/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte (a second build, from
fresh clones of both submodules, gave the same files). The build follows libretro's own recipe in the same Emscripten
3.1.46 image as `snes/`, with C++ exceptions as WebAssembly exceptions (Stella throws and catches them loading carts and
states), RetroArch without 7-Zip support (`HAVE_7ZIP=0`), and `patches/stella.patch`, whose header lists it in full:

- the code Stella says it took from z26 left out, since z26 is GPL version 2 with no "or any later version" and cannot
  be combined with RetroArch's GPL-3.0: the CompuMate, Kid Vid, MindLink, mice and trackball, the mouse driving a
  joystick, the z26 palette, and the default Supercharger header, which the patch writes from the load format's fields
  instead. `build.sh` also deletes those classes' files from its copy, so nothing compiled can include them;
- `.view()` on string streams changed to `.str()`, since Emscripten 3.1.46's libc++ 16 has no `view()`;
- on Emscripten, the input events cleared at once when emulation starts, instead of 0.5 s later on a timer thread: the
  build has no threads, and the thread's exception stopped every game from loading;
- from Stella's later libretro port (#1083), adapted to 7.0c: a stick turns a paddle relatively, with the
  `stella_paddle_analog_absolute` and `stella_paddle_analog_deadzone` options; a stick steers the driving controller;
  and the port devices Joystick (257), Paddles (1281) and Driving (1537) put that controller on port 1 or 2 in place of
  the game database's choice (RetroArch reads a port's device from a remap file, not from `retroarch.cfg`);
- a saved state that brings the paddles and the driving controller back where they were (from
  `rombie-stella-engine-2026.0.1`): `Controller::load` loaded the analog pins into a copy, so a paddle stayed where it
  was before the load, and the state now also keeps what Stella's own leaves out (the paddles' dial positions and key
  repeat, the driving controller's counters, the stick's dial positions), after Stella's own data and behind a marker,
  so a state saved by 2026.0.0 still loads;
- the picture after the game starts again (also from 2026.0.1): a new port device or a core option that starts the game
  again destroys Stella's system and creates a new one, and the libretro port kept the pointer it had taken into the
  old system's picture, so every frame after was read from freed memory. It now forgets the pointer with the system.

Stella exposes no save RAM, so a game keeps only its save states.

**Atari 7800 (ProSystem)**

```sh
git submodule update --init prosystem/RetroArch prosystem/prosystem-libretro
docker build -t rombie-prosystem prosystem
docker run --rm -v "${PWD}:/repo" rombie-prosystem sh /repo/prosystem/build.sh
```

The output lands in `prosystem/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte (a second build,
from fresh clones of both submodules, gave the same files). The build follows libretro's own recipe in the same
Emscripten 3.1.46 image as `snes/`, with no patch and RetroArch without 7-Zip support (`HAVE_7ZIP=0`). Nostalgist maps
the core name `prosystem` to the core's library name, `ProSystem`, the folder RetroArch keeps its save states in.
ProSystem plays with no BIOS file: it loads `7800 BIOS (U).rom` or `7800 BIOS (E).rom` from the system folder only
when one is there. It exposes no save RAM, so a game keeps only its save states.

**Atari Lynx (Handy)**

```sh
git submodule update --init handy/RetroArch handy/libretro-handy
docker build -t rombie-handy handy
docker run --rm -v "${PWD}:/repo" rombie-handy sh /repo/handy/build.sh
```

The output lands in `handy/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte (a second build,
from fresh clones of both submodules, gave the same files). The build follows libretro's own recipe in the same
Emscripten 3.1.46 image as `snes/`, with RetroArch without 7-Zip support (`HAVE_7ZIP=0`). Handy throws no C++
exceptions, so it needs no exception flags. Nostalgist maps the core name `handy` to the core's library name, `Handy`,
the folder RetroArch keeps its saves and save states in. `patches/handy.patch`, whose header lists it in full, leaves
out `lynx/lynxdec.cpp`, the decryption of a cart's loader that Handy's emulated boot ROM uses when it has no
`lynxboot.img`: the file states no license. `build.sh` also deletes it from its copy. So a cart starts only with a
valid `lynxboot.img` (512 bytes, passing Handy's CRC check) in the system folder; without one the core refuses to load
it. A BS93 homebrew file loads straight into RAM and needs none. A game with an EEPROM keeps its in-game save in
`<content name>.eeprom` in the save folder, which Handy writes on reset and when the core shuts down.

**Atari 5200 and Atari 8-bit computers (Atari800)**

```sh
git submodule update --init atari800/RetroArch atari800/libretro-atari800
docker build -t rombie-atari800 atari800
docker run --rm -v "${PWD}:/repo" rombie-atari800 sh /repo/atari800/build.sh
```

The output lands in `atari800/out/` with its `SHA256SUMS`, and matches the hashes above byte for byte (two builds from
fresh clones and one from a copy laid out as the source archive gave the same files). The build follows libretro's own recipe (the core as
`libretro_emscripten.bc`, linked by RetroArch's `Makefile.emscripten`) in the same Emscripten 3.1.46 image as `snes/`,
with RetroArch without 7-Zip support (`HAVE_7ZIP=0`). It does not use libretro-atari800's own libretro port: Rombie's
license scan found that `libretro/retro_utils.c` and `.h` and `retro_disk_control.h` carry the Caprice32 libretro
port's license, which forbids selling or commercial use, and that `libretro-core.c`, `core-mapper.c`, `graph.c`,
`vkbd.c`, `carts_hash.c`, `retro_vfs.c` and the headers beside them state no license. In its place:

- `port/atari800_libretro.c`, a libretro port of Rombie's own (GPL-2.0-or-later), written from `libretro.h` and
  Atari800's own sources only. It drives Atari800's headless library (`src/libatari800/`) a frame at a time, and
  supplies the keyboard, joystick and trigger functions in place of `libatari800/input.c`;
- `port/config.h`, Atari800's build configuration in place of configure's: libatari800 with sound, the cycle-exact
  display and Altirra's replacement ROMs, and none of the extras (the monitor's, the expansion cards, the hard disk,
  the Voice Box and `votrax.c`, the R: device, recording, the NTSC filter);
- `port/Makefile`, which compiles the files `src/Makefile.am` lists for libatari800, without `libatari800/input.c`,
  and the port.

`build.sh` keeps only libretro-atari800's `atari800/` folder in its work copy, and drops
`src/roms/altirra_5200_charset.c` (no license; it compiles to nothing with Altirra's ROMs on), so nothing else can be
compiled; `make-source-archive.sh` leaves the same files out of the release's archive. The core's library name is
`Atari800`, as Nostalgist expects for the core name `atari800`. Its options are `atari800_system` (`800XL (64K)`, the
default, `130XE (128K)`, `400/800 (OS B)` or `5200`; a `.a52` file always runs as a 5200), `atari800_ntscpal`
(`NTSC` or `PAL`; the 5200 is always NTSC) and `atari800_internalbasic` (`disabled` or `enabled`), read when a game
loads. The player's own system ROMs are read from the system folder under the names `5200.rom`, `ATARIXL.ROM`,
`ATARIOSB.ROM`, `ATARIOSA.ROM` and `ATARIBAS.ROM`; without one, Atari800 uses Altirra's replacement, and the
machine starts. A file it doesn't recognise is used all the same, as a custom ROM, so a wrong file of the right size
gives no picture rather than an error. A raw cartridge
(`.a52`, `.rom`, `.bin`) takes its type from its size, a 16 KB 5200 cartridge as two-chip; a `.car` file names its own.
The controls:

- **5200:** the stick (the d-pad or the left analog stick), Fire 1 (RetroPad B), Fire 2 (A), Start, Pause (Select)
  and Reset (X); the keypad on the keyboard's number row and numeric keypad, `*` on Minus and `#` on Equals.
- **Computers:** the joystick (the d-pad or the left analog stick) and Fire (B); Start and Select on the RetroPad too;
  the keyboard as typed, with Option, Select, Start and Reset on F2 to F5 (Shift+F5 a cold start), Help on F6, Break
  on F7, Clear on Home, the Atari key on the backquote, and Caps on Caps Lock, as Atari800's own frontend has them.
  The arrow keys, Right Ctrl, Alt and the Windows keys type nothing, since Rombie binds the joystick to them.
  RetroArch keeps any key it has bound for itself (by default Return for the light gun's Start and F5 for its UI
  companion), so the frontend unbinds those for the keys to reach the computer.

Save states are Atari800's own (libatari800's in-memory state). The core reports no save RAM; a disk the game writes to
is written to the copy RetroArch loaded.

**Link Cable's mGBA**

```sh
docker build -t local-mgba/wasm:2.0 mgba-link/mgba/src/platform/wasm/docker
docker run --rm --user root -v "${PWD}:/repo" -v "<folder>:/engine:ro" local-mgba/wasm:2.0 sh /repo/mgba-link/build.sh /engine
```

The Link Cable engine is mGBA plus two files of Rombie's own, `link-main.c` and its `CMakeLists.txt`, which hold no
mGBA code and are not in this repo; MPL-2.0 covers mGBA's files, not the larger work. `<folder>` is the folder that
holds those two. `patches/CMakeLists.txt.patch` is the one line added to mGBA's root `CMakeLists.txt` to build
them as a target. With Rombie's two files from the same release, the output matches the hashes above byte for
byte.

**Netplay engine**

```sh
docker build -t rombie-netplay netplay
docker run --rm -v "${PWD}:/repo" rombie-netplay sh /repo/netplay/build.sh
```

The output lands in `netplay/out/` with its `SHA256SUMS`, and matches the latest netplay release's hashes above byte for byte;
`netplay/README.md` has the details.

## Releases

Each engine is released on its own, named like Rombie's PS2 engine: tag `rombie-<engine>-engine-<version>`
(`rombie-snes-engine-2026.0.0` for `snes/`, `rombie-link-cable-engine-2026.0.0` for `mgba-link/`,
`rombie-netplay-engine-2026.0.0` for `netplay/`, `rombie-clownmdemu-engine-2026.0.0` for `clownmdemu/`,
`rombie-gearsystem-engine-2026.0.0` for `gearsystem/`, `rombie-stella-engine-2026.0.0` for `stella/`,
`rombie-prosystem-engine-2026.0.0` for `prosystem/`, `rombie-handy-engine-2026.0.0` for `handy/`,
`rombie-atari800-engine-2026.0.0` for `atari800/`), release name "Rombie SNES Engine 2026.0.0", "Rombie Link Cable
Engine 2026.0.0", "Rombie Netplay Engine 2026.0.0", "Rombie ClownMDEmu Engine 2026.0.0", "Rombie Gearsystem Engine
2026.0.0", "Rombie Stella Engine 2026.0.0", "Rombie ProSystem Engine 2026.0.0", "Rombie Handy Engine 2026.0.0" or
"Rombie Atari800 Engine 2026.0.0". Versions are year-based (`YYYY.N.patch`).
Each release attaches the full-source archive that `make-source-archive.sh` makes: this repo's files for that
folder at the tag, plus its submodules at the pinned commits. The `handy` archive leaves out Handy's
`lynx/lynxdec.cpp`, which states no license and which the build does not compile. The `atari800` archive holds only
libretro-atari800's `atari800/` folder, without `src/roms/altirra_5200_charset.c`, as the build does.

```sh
docker run --rm -v "${PWD}:/repo" -w /repo rombie-snes sh make-source-archive.sh snes rombie-snes-engine-2026.0.0
```

The build scripts also build from an extracted source archive. The SNES and netplay builds then match the hashes
above as well. mGBA's version stamp needs git, so a build from an archive stamps "(unknown)" and its wasm is not byte for
byte the shipped one.

## Licenses

`LICENSES/` holds the full texts: `GPL-3.0.txt` (RetroArch's `COPYING`), `GPL-2.0.txt` (Supafaust's `COPYING`),
`MPL-2.0.txt` (mGBA's `LICENSE`), `AGPL-3.0.txt` (ClownMDEmu's `LICENCE.txt`) `emu2413-MIT.txt` (emu2413's `LICENSE`), `LGPL-2.1.txt` (the text Blip_Buffer and Sms_Snd_Emu's headers refer to, which Gearsystem
does not carry; it is the SPDX License List's `LGPL-2.1-only` text), `bupboop-zlib.txt` (ProSystem's
`bupboop/License.txt`) and `handy-zlib.txt` (Handy's `lynx/license.txt`), the last two with LF line endings, each
copied from the project at the pinned commit where it has one (Gearsystem's own `LICENSE` is the same text as `GPL-3.0.txt`). Every upstream project stays under its own license. The files written for this repo (build scripts,
Dockerfile, patches, this README) are under the license of what they build: GPL-3.0-or-later in `snes/` and at the
root, except the Supafaust patch, which stays under Supafaust's GPL-2.0-or-later, MPL-2.0 in `mgba-link/`,
GPL-2.0-or-later in `netplay/`, whose engine links GPL-2.0-or-later cores (and, in its Gearsystem build, GPL-3.0-or-later
Gearsystem, which the same files then combine with under version 3, and in its ClownMDEmu build AGPL-3.0-or-later
ClownMDEmu, likewise), and GPL-3.0-or-later in `clownmdemu/` (RetroArch's), beside the AGPL-3.0-or-later ClownMDEmu it
builds. `patches/clownmdemu.patch`, in both folders, is a change to ClownMDEmu and stays under its AGPL-3.0-or-later. The ClownMDEmu build also compiles in libraries under
their own licenses, listed with their commits in `.docs/licenses.md` of Rombie and here: clown68000 and clownz80
(AGPL-3.0, with the core), clowncommon, clownresampler and clowncd (0BSD), libchdr (BSD-3-Clause) with its LZMA SDK
(public domain), miniz (MIT) and Zstandard decoder (BSD-3-Clause), and libretro-common's headers (MIT). The Gearsystem build compiles in, under their own licenses: Blip_Buffer 0.4.1 and
Sms_Snd_Emu 0.1.4 (LGPL-2.1-or-later), Stereo_Buffer 0.3.0 (GPL-2.0-or-later), miniz 3.1.2 (MIT, with public-domain
parts; its zlib-compatible `MZ_VERSION` string reads 11.3.2), emu2413 1.6.2 (MIT) and `libretro.h` (MIT). fceumm's own copy of its license, `Copying`, is an older printing of `GPL-2.0.txt`.
In `stella/` the files are GPL-3.0-or-later (RetroArch's), beside the GPL-2.0-or-later Stella it builds;
`patches/stella.patch` is a change to Stella and stays under its GPL-2.0-or-later (Stella's `Copyright.txt`: "either
version 2 of the License, or any later version"; its `License.txt` is the GPL-2.0 text, as `GPL-2.0.txt`). The Stella
build compiles in, under their own licenses: JSON for Modern C++ 3.11.3 (MIT), Blargg's NTSC filter (LGPL-2.1-or-later),
RSA Data Security's MD5 code (its own notice, in `MD5.hxx`), David Welch's Thumbulator (public domain) and `libretro.h`
(MIT). The netplay engine's Stella build compiles in the same, with the same patch.
In `prosystem/` the files are GPL-3.0-or-later (RetroArch's), beside the GPL-2.0-or-later ProSystem it builds (each
`core/` file: "either version 2 of the License, or (at your option) any later version"; its `License.txt` is an older
printing of `GPL-2.0.txt`). The ProSystem build compiles in, under their own licenses: Ron Fries' TIA and POKEY sound
(version 2 of the GNU Library General Public License, whose section 3 lets them go under the GPL, and so under version 3
with RetroArch; their legend stays in the source), Osman Celimli's CoreTone (zlib, `bupboop-zlib.txt`) and libretro-common
(MIT). The netplay engine's ProSystem build compiles in the same, with `netplay/patches/prosystem.patch` (GPL-2.0-or-later,
as ProSystem).
In `handy/` the files are GPL-3.0-or-later (RetroArch's), beside Handy, which is zlib (`handy-zlib.txt`: "Copyright (c)
2004 K. Wilkins", in every `lynx/` file with a header; the repo has no license file of its own). The Handy build
compiles in, under their own licenses: Blip_Buffer 0.4.1 (LGPL-2.1-or-later) and Stereo_Buffer 0.3.0
(GPL-2.0-or-later). `patches/handy.patch` is a change to Handy and stays under its zlib license; its header and a
"Changed for Rombie" comment at each change mark the altered files, as zlib asks. `lynx/lynxdec.cpp`, which states no
license, is not in the build. The netplay engine's Handy build compiles in the same, with `netplay/patches/handy.patch`,
which holds the same boot ROM change and adds the ComLynx link; it is zlib as Handy, marked the same way.
In `atari800/` the build files are GPL-3.0-or-later (RetroArch's), and the port (`port/`) is GPL-2.0-or-later, as the
Atari800 it builds (each compiled `src/` file: "either version 2 of the License, or (at your option) any later version";
its `COPYING` is the GPL-2.0 text, as `GPL-2.0.txt`). The Atari800 build compiles in, under their own licenses: Ron
Fries' POKEY sound header (`pokeysnd.h`, version 2 of the GNU Library General Public License, as ProSystem's; its
`pokeysnd.c` is GPL-2.0-or-later), Jake Janovetz's Remez filter header (`remez.h`, GNU Library General Public License
version 2 or later; `remez.c` is GPL-2.0-or-later), Avery Lee's
Altirra replacement OS, BASIC and 5200 OS ROMs (`src/roms/`, "Copying and distribution of this file, with or without
modification, are permitted in any medium without royalty provided the copyright notice and this notice are
preserved"; the notice stays in each file) and `libretro.h` (MIT). No MAME, Genesis Plus GX or snes9x code is
compiled: `votrax.c`, which came from MAME and PinMAME, is in neither the build nor its configuration.
pcsx_rearmed's `COPYING` is GPL-2.0 as well; the BSD-3-Clause and public-domain parts it compiles in are listed in
`netplay/README.md`.

clear &&                                                                  \
cp clay/clay.h clay.c && 		                                          \
mkdir -p build &&                                                         \
clang                                                                     \
-Os                                                                       \
-DCLAY_WASM                                                               \
-mbulk-memory                                                             \
--target=wasm32                                                           \
-nostdlib                                                                 \
-Wl,--strip-all                                                           \
-Wl,--no-entry                                                            \
-Wl,--export-dynamic 			                                          \
-Wl,--export=__heap_base                                                  \
-Wl,--initial-memory=655360000                                            \
-o build/index.wasm                                                       \
*.c                                                                       \
components/*.c                                                            \
utility/*.c                                                               \
-v                                                                        \
-O0                                                                       \
-g &&                                                                     \
cp clay/renderer.html build/index.html &&                                 \
cp -r fonts/ build/fonts  &&                                              \
rm clay.c
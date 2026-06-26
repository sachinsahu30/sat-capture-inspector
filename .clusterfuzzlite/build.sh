#!/bin/bash -eu

COMMON_SRC="src/*.cpp src/pipeline/*.cpp"
COMMON_FLAGS="-std=c++17 -Iinclude -Wall -Wextra"

mkdir -p "$OUT"

$CXX $CXXFLAGS $COMMON_FLAGS $COMMON_SRC fuzz/archive_fuzzer.cc \
  $LIB_FUZZING_ENGINE -o "$OUT/archive_fuzzer"

$CXX $CXXFLAGS $COMMON_FLAGS src/reader.cpp src/codec.cpp fuzz/codec_fuzzer.cc \
  $LIB_FUZZING_ENGINE -o "$OUT/codec_fuzzer"

$CXX $CXXFLAGS $COMMON_FLAGS src/reader.cpp src/codec.cpp src/rules.cpp \
  fuzz/rules_fuzzer.cc $LIB_FUZZING_ENGINE -o "$OUT/rules_fuzzer"

cp fuzz/dictionary.txt "$OUT/archive_fuzzer.dict"
cp fuzz/dictionary.txt "$OUT/codec_fuzzer.dict"
cp fuzz/dictionary.txt "$OUT/rules_fuzzer.dict"

for target in archive_fuzzer codec_fuzzer rules_fuzzer; do
  corpus_dir="fuzz/corpus/$target"
  if [ -d "$corpus_dir" ]; then
    (cd "$corpus_dir" && zip -q -r "$OUT/${target}_seed_corpus.zip" .)
  fi
done

#!/usr/bin/env bash
set -euo pipefail
dir=$(find firmware -maxdepth 1 -type d -name 'KANI_Calibrador_S3_v[0-9]*' | sort -V | tail -1)
name=$(basename "$dir")
v=${name##*_v}
[[ "$v" =~ ^[0-9]+$ ]]
grep -qx "#define KANI_VERSION $v" "$dir/$name.ino"
cmp "$dir/partitions.csv" firmware/KANI_Calibrador_S3_v36/partitions.csv
out="${RUNNER_TEMP:-/tmp}/kani"
mkdir -p "$out"
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=default_8MB --output-dir "$out/build" "$dir"
bin="$out/build/$name.ino.bin"
size=$(stat -c%s "$bin")
(( size >= 500000 && size <= 2621440 ))
hash=$(sha256sum "$bin" | cut -d' ' -f1)
cp "$bin" "$out/$hash.bin"
echo "KANI-S3-1 $v $size $hash" > "$out/manifest.txt"

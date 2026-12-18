#!/bin/bash
set -e
APP_NAME=$(basename $(pwd))
BUILD_DIR="build"
SYNC_DIR="/mnt/d/Desktop/Burn_esp32"
echo "开始打印"
idf.py build
mkdir -p "$SYNC_DIR"
cp "$BUILD_DIR/bootloader/bootloader.bin" "SYNC_DIR"
cp "$BUILD_DIR/partition_table/partition-table.bin" "SYNC_DIR"
cp "$BUILD_DIR/$APP_NAME.bin" "SYNC_DIR"
echo "固件已经同步"

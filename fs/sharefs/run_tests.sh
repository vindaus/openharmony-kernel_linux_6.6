#!/bin/bash
# Test script for SHAREFS KUnit tests

set -e

echo "Building SHAREFS KUnit tests..."

# Build the kernel modules
make -C /lib/modules/$(uname -r)/build M=$(pwd) modules

echo "Loading SHAREFS module..."
# Load the main sharefs module first (if not already loaded)
sudo modprobe sharefs || echo "sharefs module may not be built yet"

echo "Loading test module..."
# Load the test module
sudo insmod test_sharefs_create.ko

echo "Running tests via dmesg..."
# Check test results in dmesg
sudo dmesg | grep -i "sharefs_create" | tail -20

echo "Unloading modules..."
# Clean up
sudo rmmod test_sharefs_create || true
sudo rmmod sharefs || true

echo "Test execution completed."
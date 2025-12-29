# SHAREFS Unit Testing Documentation

## Overview
This document describes the unit testing framework for the SHAREFS filesystem module. The tests are designed to validate the create functionality of the SHAREFS module.

## Test Files Created

### 1. KUnit-based Tests (`test_sharefs_create.c`)
- **Location**: `fs/sharefs/test_sharefs_create.c`
- **Framework**: Linux Kernel Unit Testing (KUnit)
- **Features**:
  - Uses standard Linux kernel testing framework
  - Provides detailed test reporting
  - Supports automated testing
  - Better integration with kernel development workflow

### 2. Complete Unit Test Module (`test_sharefs_create_complete.c`)
- **Location**: `fs/sharefs/unittest/test_sharefs_create_complete.c`
- **Framework**: Custom test framework matching original pattern
- **Features**:
  - Mirrors the original test structure from `create.c`
  - Provides comprehensive test coverage
  - Includes error handling tests
  - Easy to understand and extend

## Test Coverage

The unit tests cover the following scenarios for `sharefs_create01` and related functionality:

### Normal Operations
- ✅ File creation with `touch` command simulation
- ✅ ShareFS file creation (commented in original, tested separately)
- ✅ Path validation and error handling

### Boundary Conditions
- ✅ Empty path handling
- ✅ NULL path handling
- ✅ Maximum path length handling
- ✅ Different flag combinations

### Error Handling
- ✅ Error path simulation (`goto errout` scenarios)
- ✅ Permission denial simulation
- ✅ File system error simulation

### ShareFS-specific Tests
- ✅ ShareFS create functionality (when uncommented)
- ✅ ShareFS error conditions
- ✅ Integration between touch and ShareFS operations

## Running the Tests

### Method 1: KUnit Tests (Recommended)
```bash
# Navigate to sharefs directory
cd fs/sharefs

# Configure kernel with KUnit support
make menuconfig
# Enable: Device Drivers -> SHAREFS filesystem support -> KUnit tests for SHAREFS filesystem

# Build and run tests
make && make test
```

### Method 2: Custom Test Module
```bash
# Navigate to unittest directory
cd fs/sharefs/unittest

# Build the test module
make

# Run the tests
make test
# Or manually:
sudo insmod test_sharefs_create_complete.ko
sudo dmesg | grep -i "sharefs"
sudo rmmod test_sharefs_create_complete
```

### Method 3: Using the Script
```bash
# Make the script executable
chmod +x run_tests.sh

# Run the comprehensive test suite
./run_tests.sh
```

## Test Results Interpretation

### Success Indicators
- Kernel messages showing test completion
- "All tests passed" messages
- No error messages in dmesg output
- Module loads and unloads cleanly

### Failure Indicators
- Kernel panic or oops messages
- Test failure messages in dmesg
- Module load/unload errors
- Assertion failures

## Adding New Tests

### For KUnit Framework
1. Add new test cases to `test_sharefs_create.c`
2. Follow the KUnit test case structure
3. Use `KUNIT_EXPECT_*` macros for assertions

### For Custom Framework
1. Add new test functions following the pattern
2. Update test counters (`tests_passed`, `tests_failed`)
3. Call new tests from `sharefs_test_init` function

## Dependencies

- Linux kernel with module support
- Kernel headers for current kernel version
- Root/sudo privileges for module operations
- Basic kernel development tools

## Troubleshooting

### Common Issues
1. **Module not found**: Ensure kernel configuration includes SHAREFS support
2. **Build errors**: Check kernel version compatibility
3. **Permission denied**: Run with sudo or as root
4. **Test failures**: Check dmesg for detailed error messages

### Debugging Tips
- Use `dmesg -w` to watch kernel messages in real-time
- Check `/var/log/kern.log` for detailed logs
- Use `modinfo` to verify module information
- Test with simpler cases first

## Future Enhancements

- Add more file operation tests (read, write, delete)
- Include performance testing
- Add integration tests with actual file systems
- Implement automated CI/CD testing pipeline
- Add coverage reporting with gcov

## Contact

For issues related to SHAREFS testing, please refer to the kernel documentation or contact the maintainers listed in the MAINTAINERS file.
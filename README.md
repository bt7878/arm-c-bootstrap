# arm-c-bootstrap

A simple standalone C bootstrap for bare-metal ARM64 machines.

Designed to be compiled with aarch64-none-elf-gcc.

Run with the compiled elf with:

```
qemu-system-aarch64 -M virt -cpu cortex-a57 -nographic -kernel arm-c-bootstrap
```

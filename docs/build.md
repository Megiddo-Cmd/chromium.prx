# Build and verification

The repository expects the PSPDEV toolchain to be available through `psp-config`. A normal build is:

```sh
make clean
make
make install
```

The sandbox does not include a PSPDEV cross-compiler by default, so a host-only shell cannot prove the PRX link step. On a machine with PSPSDK installed, the first acceptance check is that `chromium.prx` is produced without unresolved imports. The second check is loading it as a VSH plugin under ARK-5 and collecting the startup/stop log.

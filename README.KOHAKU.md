# KohakuBIOS (experimental)

Unofficial MrChromebox coreboot fork for Samsung Galaxy Chromebook (XE930QCA / KOHAKU) only. Base branch: MrChromebox-2609. No hardware validation yet. Do not flash until the build, recovery plan and device identity have been verified.

## Setup options

In the UEFI setup, use the CFR forms **KOHAKU Power** and **KOHAKU Devices**.

| Option | Default | Choices |
| --- | --- | --- |
| PL1 | 12 W | 5–25 W |
| PL2 | 51 W | 10–51 W |
| PL1 Tau | Auto (upstream request 28 s) | Auto, 4, 8, 16, 28 s |
| Internal WLAN | Enabled | Enabled / Disabled |
| Internal Bluetooth | Enabled | Enabled / Disabled (requires WLAN enabled) |

Settings take effect after saving and rebooting. Restore these options to their defaults to recover upstream behavior. A full power cycle may be needed to validate CNVi enumeration. No change to EC firmware or thermal protection is intended. PL1 above 15 W is experimental and requires adequate cooling; 25 W is not a validated sustained operating point. Hardware/OS/EC limits may override power settings. Tau is an averaging constant, not a fixed PL2 duration. Wireless disable is not guaranteed to physically remove power.

## Build

Use GitHub Actions → Build KOHAKU firmware (enable Actions on the fork first if necessary), or follow the upstream [build documentation](https://docs.mrchromebox.tech/docs/support/compiling.html) and run:

```sh
git submodule update --init --checkout --recursive
make crossgcc-i386 CPUS=$(nproc)
./build-uefi.sh kohaku
```

On successful builds from `MrChromebox-2609`, the workflow uploads an Actions artifact and automatically publishes an experimental GitHub pre-release at https://github.com/Yccci/KohakuBIOS/releases. Each release has a unique run/attempt/commit tag and includes the raw ROM, SHA256SUMS, SOURCE-COMMIT.txt and build.config. Pre-releases are not marked as stable or Latest. Verify the checksum with `sha256sum -c SHA256SUMS` before use. Never flash a ROM for another board. Back up the original full SPI ROM and EFI data, and prepare a recovery method before any flash. Refer to [manual flashing](https://docs.mrchromebox.tech/docs/firmware/manual-flashing.html) and [unbricking](https://docs.mrchromebox.tech/docs/support/unbricking/) in upstream documentation.

## Validation checklist

- Confirm build and ROM board/configuration; verify SHA-256.
- Confirm firmware setup exposes all five options and preserves settings across reboot.
- Check cold boot, warm reboot, suspend/resume, USB-C, touch, NVMe, Windows and macOS.
- Verify power limits with MSR/MMIO readback and temperatures under load; start with stock defaults.
- Verify WLAN and Bluetooth enumeration with both enabled, Bluetooth disabled, both disabled, then re-enabled.
- Never disable thermal protections; no automatic flashing.

Upstream coreboot licenses and third-party licenses remain in force.

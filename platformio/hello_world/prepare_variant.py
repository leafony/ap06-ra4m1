from pathlib import Path
from shutil import copy2

Import("env")

# The Renesas builder reads its compiler flags, FSP files and board sources
# from one variant directory. Assemble it in the build tree for this project.
framework = Path(env.PioPlatform().get_package_dir("framework-arduinorenesas-uno"))
base = framework / "variants" / "MINIMA"
ap06 = Path(env.subst("$PROJECT_DIR")) / "variants" / "AP06"
variant = Path(env.subst("$BUILD_DIR")).resolve() / "ap06-variant"
variant.mkdir(parents=True, exist_ok=True)

for name in ("cflags.txt", "cxxflags.txt", "defines.txt",
             "elc_defines.h", "tusb_config.h", "pinmux.inc", "memory_regions.ld"):
    copy2(base / name, variant / name)
for name in ("common_data.c", "main.c"):
    copy2(base / "tmp_gen_c_files" / name, variant / name)
for name in ("bsp_pin_cfg.h", "pins_arduino.h", "variant.cpp"):
    copy2(ap06 / name, variant / name)

# Use the AP06 pin configuration in the shared FSP headers, too.
(variant / "includes.txt").write_text(
    f'"-I{variant.as_posix()}"\n' + (base / "includes.txt").read_text()
)

# The ROM SCI loader writes the sketch at address zero. Keep the Arduino
# runtime sections, including the interrupt table it relocates into RAM.
linker = (base / "fsp.ld").read_text()
for marker, addition in (
    ("INCLUDE memory_regions.ld", "FLASH_IMAGE_START = FLASH_START;"),
    ("__Vectors_End = .;", (ap06 / "options.ld").read_text()),
):
    if linker.count(marker) != 1:
        raise ValueError(f"Unexpected Arduino linker script: {marker}")
    linker = linker.replace(marker, marker + "\n" + addition)
(variant / "fsp.ld").write_text(linker)
env.Depends("$BUILD_DIR/${PROGNAME}.elf", str(variant / "fsp.ld"))

env.BoardConfig().update("build.variant", str(variant))
env.Append(LIBPATH=[str(base / "libs")])
# Serial uses the AZ01C UART bridge. The core's native USB descriptors
# require a USB VID/PID even when NO_USB is selected.
env.AddBuildMiddleware(lambda node: None, "*/usb/USB.cpp")

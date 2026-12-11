# Prusa MINI con pantalla FYSETC y Dragon HF

Firmware en inglés y español para la Original Prusa MINI/MINI+ con placa Buddy. La rama `custom/mini-fysetc-dragon` parte de `v8.0.3`, la versión estable más reciente para la MINI verificada el 11 de diciembre de 2026. [Notas de la versión](https://github.com/prusa3d/Prusa-Firmware-Buddy/releases/tag/v8.0.3) · [Historial de la MINI](https://help.prusa3d.com/changelog/mini)

## Qué cambia

El parche para el LCD está en [`src/gui/display_hw_checks_MINI.cpp`](src/gui/display_hw_checks_MINI.cpp). Los bucles normal y mínimo de la interfaz dejan de consultar periódicamente el estado del ST7789V por SPI y de reinicializarlo ante una respuesta inválida. Reproduce en 8.0.3 el comportamiento del build `no_reinit_lcd` de 6.0.4 publicado por CuriousTimo. El LCD Fix 8.0.2 todavía podía reiniciar el panel cuando la lectura fallaba, y en este equipo se observaron destellos blancos intermitentes. La inicialización al arrancar y al abrir una pantalla de error sigue a cargo de Prusa. Esta rama utiliza el watchdog y las protecciones térmicas de boquilla y cama de la base oficial. Si el panel pierde realmente la comunicación durante el uso, puede quedar en blanco hasta que reinicies la impresora. [Descripción de los parches históricos y de LCD Fix](https://github.com/CuriousTimo/Prusa-Firmware-Buddy#the-patch) · [Publicación de 6.0.4 no_reinit_lcd](https://github.com/prusa3d/Prusa-Firmware-Buddy/issues/3277#issuecomment-2241533860)

| Componente | Configuración |
| --- | --- |
| Bondtech Dual Drive | **415 pasos/mm** y dirección **Wrong**, guardados en la EEPROM con el menú experimental. Se conserva el campo de configuración de Prusa `Axis Steps Per Unit E0`, cuyo signo almacena la dirección. |
| Phaetus Dragon HF | Usa el cartucho y el termistor originales de la MINI y una ventana de 50 s en el Heater Test de la boquilla. |
| SuperPINDA | Se conserva el ajuste físico que resolvió la colisión con la cama. La primera capa está calibrada. |
| Ejes, Mesh Bed Leveling e Input Shaper | Configuración de fábrica de 8.0.3. Selecciona el perfil MINI con Input Shaper en PrusaSlicer. [Guía de perfiles](https://help.prusa3d.com/es/article/input-shaper-mk4-s-mk3-9-s-mk3-5-s-xl-mini-_451816) |

### Heater Test del Dragon HF

En la prueba con la ventana original de **42 s**, el Dragon HF tenía instalada la funda de silicona y usaba el cartucho de **24 V / 40 W** y el termistor originales de la MINI. La impresora mostró una **X en la boquilla** a **122–124 °C** y empezó a enfriar. Con esos mismos componentes en el hotend original, la prueba pasó. Según la comprobación en la impresora, la lectura era correcta y el Dragon tardaba más en calentarse. Queda por cuantificar cuánto aportan la masa térmica del conjunto y las pérdidas de calor de ese montaje. [Cartucho original](https://www.prusa3d.com/product/hotend-heater-cartridge-24v-40w-mini/) · [Manual del Dragon HF](https://github.com/Phaetus/Dragon-HF/blob/main/Instructions%20Sheet/Dragon%20HF%20instruction%20sheet.pdf)

En esta rama, el Heater Test `M1987` de la boquilla mide durante **50 s** desde los **40 °C**, con el cartucho a plena potencia y un rango final de **130 a 190 °C**. Es una ventana 8 s más larga que la de Prusa para la boquilla. Al cerrar la prueba, el firmware desactiva el calentador y empieza el enfriamiento. Una pantalla roja con código térmico requiere seguir el diagnóstico del código que aparezca. [Parámetros MINI](src/common/selftest/selftest_MINI.cpp) · [Ejecución de la prueba](src/common/selftest/heaters_selftest.cpp) · [Diagnóstico de Prusa](https://help.prusa3d.com/es/article/fallo-selftest-mini-mini_112055)

El soporte de PETG requiere sustituirse por uno adecuado al montaje y su temperatura antes de volver a calentar. Completa el Heater Test antes de volver a imprimir.

## Validaciones del firmware

Pasaron las 864 pruebas unitarias de Prusa en Ubuntu x86-64 con la ventana de 50 s. Una prueba aislada de los dos bucles de la interfaz simuló cuatro respuestas SPI inválidas. La base intentó reiniciar el panel cuatro veces por bucle y la rama personalizada registró cero lecturas y cero reinicios. En la impresora, el panel FYSETC dejó de parpadear. El BBF de la rama contiene una ventana de 50 s y un rango de 130 a 190 °C para la boquilla, y una ventana de 60 s para la cama. Queda pendiente el Heater Test en el Dragon HF instalado.

## Descarga y verificación

Descarga el artefacto **mini-en-es-fysetc-dragon** de una ejecución correcta de [Build MINI FYSETC firmware](https://github.com/RodrigoSalto/Prusa-Firmware-Buddy/actions/workflows/build-mini-fysetc.yml). Cada compilación publica el BBF y `SHA256SUMS` en un ZIP con una retención de 90 días. Conserva juntos los archivos extraídos y valida el BBF desde ese directorio.

```sh
shasum -a 256 -c SHA256SUMS
```

La compilación con la ventana de **50 s** es **8.0.3+17116**. [Commit de compilación](https://github.com/RodrigoSalto/Prusa-Firmware-Buddy/commit/8767e735595c225814d0471b840c46256d41fd11) · [Ejecución exitosa](https://github.com/RodrigoSalto/Prusa-Firmware-Buddy/actions/runs/48853581229) · [Artefacto ZIP](https://github.com/RodrigoSalto/Prusa-Firmware-Buddy/actions/runs/48853581229/artifacts/16560396592)

SHA-256 de `mini-en-es-fysetc-dragon.bbf`

`d98ccd92452b21290bb5bfca0aba893eb7b4bfb6e50402827aab2f58d0ffb1f0`

La compilación anterior, **8.0.3+17113**, usa la ventana de **42 s**. [Artefacto anterior y su checksum](https://github.com/RodrigoSalto/Prusa-Firmware-Buddy/actions/runs/48840854349/artifacts/16553737967)

## Compilación local

Usa Ubuntu 24.04 x86-64 con Python 3.12, Git y las herramientas de compilación del sistema. En Apple Silicon puedes usar GitHub Actions o un entorno Linux x86-64, ya que el SDK ESP8266 de Prusa no admite macOS ARM directamente.

```sh
sudo apt-get update
sudo apt-get install build-essential ca-certificates gettext git python3 python3-venv unzip xz-utils
git clone --branch custom/mini-fysetc-dragon https://github.com/RodrigoSalto/Prusa-Firmware-Buddy.git
cd Prusa-Firmware-Buddy
python3 utils/build.py --preset mini-en-es --build-type release --bootloader yes --final
(cd build/products && sha256sum mini-en-es_release_boot_*.bbf > SHA256SUMS)
```

Prusa descarga las herramientas fijadas en `utils/bootstrap.py`. El BBF se genera en `build/products/` e incluye el bootloader oficial de la MINI que empaqueta esta base. El hash identifica los bytes de una compilación concreta. Usa el archivo `SHA256SUMS` que acompañe al BBF que vayas a instalar.

## Instalación manual y recuperación

1. Anota el Live Z de la lámina, el resultado de la primera capa y los ajustes persistentes del Bondtech. Conserva una copia del BBF que ya funcionaba en tu equipo o del firmware oficial para MINI/MINI+. El BBF personalizado carece de firma oficial. Si la Buddy aún está en estado de fábrica, consulta la guía de Prusa y verifica su revisión antes de intervenir el apéndice o el jumper. [Firmware personalizado en MINI/MINI+](https://help.prusa3d.com/article/flashing-custom-firmware-mini-mini_14)
2. Verifica el SHA-256 y copia solo el BBF elegido a la raíz de un USB FAT32. Con la impresora inactiva, conecta el USB y pulsa Reset. Si la versión es igual o anterior a la instalada, pulsa el dial dos veces inmediatamente después de Reset. Confirma **FLASH** en la pantalla y espera a que termine con la alimentación conectada. [Actualización por USB y método alternativo](https://help.prusa3d.com/es/article/actualizacion-de-firmware-mini-mini_124784)
3. Comprueba la pantalla desde el arranque y en los menús. Confirma los **415 pasos/mm** y **Wrong** en **Configuración → Configuración de hardware** manteniendo pulsado el dial sobre esa opción. Si se perdieron los valores, restáuralos con **Guardar y volver** y compruébalos tras reiniciar. Tras resolver el problema térmico y sustituir el soporte, comprueba el calefactor, la extrusión, el sondeo y la primera capa antes de imprimir. [Ajustes experimentales de Prusa](https://help.prusa3d.com/es/article/ajustes-experimentales-mk4-s-mk3-9-s-mk3-5-s-xl-mini-_264396) · [Bondtech para MINI](https://www.bondtech.se/product/ifs-extruder-for-prusa-mini/)
4. Para recuperar una versión anterior o volver a la oficial, repite el procedimiento con un USB FAT32 que contenga solo el BBF de recuperación para la MINI. Si la pantalla sigue en blanco con la impresora inactiva, prueba un arranque en frío y revisa el cable con la máquina desconectada. Usa una pantalla funcional para confirmar **FLASH**. Tras volver a una versión anterior, revisa los valores almacenados antes de mover los ejes o calentar. [Guía de recuperación por USB](https://help.prusa3d.com/es/article/actualizacion-de-firmware-mini-mini_124784#metodo-alternativo-version-de-firmware-mas-antigua)

## Futuras actualizaciones

1. Consulta el historial oficial de la MINI. Añade `upstream` si falta con `git remote add upstream https://github.com/prusa3d/Prusa-Firmware-Buddy.git` y descarga sus etiquetas con `git fetch upstream --tags`.
2. Desde la rama personalizada, crea una rama temporal y fusiona la nueva etiqueta estable compatible. Revisa los cambios de Prusa en las dos rutas de comprobación del LCD y confirma el preset `mini-en-es`. Ejecuta `git diff --check vNUEVA` y `git diff --name-only vNUEVA`, reemplazando `vNUEVA` por la etiqueta. Las diferencias funcionales esperadas son el comportamiento del LCD y la ventana del Heater Test de la boquilla.
3. Compila la rama candidata y comprueba el BBF. Integra la candidata en `custom/mini-fysetc-dragon` con `git merge --ff-only` y publica la rama en `origin` para que Actions genere su artefacto. Descárgalo, verifica el SHA-256 y actualiza el registro de compilación de este README con la etiqueta, el commit, la ejecución y el hash. Un cambio exclusivo de `README.md` no activa otra compilación.

---

# Buddy
This repository includes source code and firmware releases for the Original Prusa 3D printers based on the 32-bit ARM microcontrollers.

The currently supported models are:
- Original Prusa MINI/MINI+
- Original Prusa MK3.5
- Original Prusa MK3.9
- Original Prusa MK4
- Original Prusa XL
- Prusa CORE One

## Getting Started

### Requirements

- Python 3.8 or newer
- system installation of Python's `requests` package (use either pip or your system package manager)

### Cloning this repository

Run `git clone https://github.com/prusa3d/Prusa-Firmware-Buddy.git`.

### Building (on all platforms, without an IDE)

Run `python utils/build.py`. The binaries are then going to be stored under `./build/products`.

- Without any arguments, it will build a release version of the firmware for all supported printers and bootloader settings.
- Use `--build-type` to select build configurations to be built (`debug`, `release`).
- Use `--preset` to select for which printers the firmware should be built.
- By default, it will build the firmware in "prerelease mode" set to `beta`. You can change the prerelease using `--prerelease alpha`, or use `--final` to build a final version of the firmware.
- Use `--host-tools` to include host tools in the build
- Find more options using the `--help` flag!

#### Examples:

Build the firmware for MINI and XL in `debug` mode:

```bash
python utils/build.py --preset mini,xl --build-type debug
```

Build the firmware for MINI using a custom version of gcc-arm-none-eabi (available in `$PATH`) and use `Make` instead of `Ninja` (not recommended):

```bash
python utils/build.py --preset mini --toolchain cmake/AnyGccArmNoneEabi.cmake --generator 'Unix Makefiles'
```

#### Windows 10 troubleshooting

If you have python installed and in your PATH but still getting cmake error `Python3 not found.` Try running python and python3 from cmd. If one of it opens Microsoft Store instead of either opening python interpreter or complaining `'python3' is not recognized as an internal or external command,
operable program or batch file.` Open `manage app execution aliases` and disable `App Installer` association with `python.exe` and `python3.exe`.

### Development

The build process of this project is driven by CMake and `build.py` is just a high-level wrapper around it. As most modern IDEs support some kind of CMake integration, it should be possible to use almost any editor for development. Below are some documents describing how to setup some popular text editors.

- [Visual Studio Code](doc/editor/vscode.md)
- [Vim](doc/editor/vim.md)
- [Eclipse, STM32CubeIDE](doc/editor/stm32cubeide.md)
- [Other LSP-based IDEs (Atom, Sublime Text, ...)](doc/editor/lsp-based-ides.md)

#### Contributing

If you want to contribute to the codebase, please read the [Contribution Guidelines](doc/contributing.md).

#### XL and Puppies

With the XL, the situation gets a bit more complex. The firmware of XLBuddy contains firmwares for the puppies (Dwarf and Modularbed) to flash them when necessary. We support several ways of dealing with those firmwares when developing:

1. Build Dwarf/Modularbed firmware automatically and flash it on startup by XLBuddy (the default)
    - The Dwarf & ModularBed firmware will be built from this repo.
    - The puppies are going to be flashed on startup by the XLBuddy. The puppies have to be running the [Puppy Bootloader](http://github.com/prusa3d/Prusa-Bootloader-Puppy).

2. Use pre-built Dwarf/Modularbed firmware and flash it on startup by xlBuddy
    - Specify the location of the .bin file with `DWARF_BINARY_PATH`/`MODULARBED_BINARY_PATH`.
    - For example
    ```
    cmake .. --preset xl_release_boot -DDWARF_BINARY_PATH=/Downloads/dwarf-4.4.0-boot.bin
    ```

3. Do not include any puppy firmware, and do not flash the puppies by XLBuddy.
    ```
    -DENABLE_PUPPY_BOOTLOAD=NO
    ```
    - With the `ENABLE_PUPPY_BOOTLOAD` set to false, the project will disable Puppy flashing & interaction with Puppy bootloaders.
    - It is up to you to flash the correct firmware to the puppies (noboot variant).

5. Keep bootloaders but do not write firmware on boot.
    ```
    -DPUPPY_SKIP_FLASH_FW=YES
    ```
    - With the `PUPPY_SKIP_FLASH_FW` set to true, the project will disable Puppy flashing on boot.
    - You can keep other puppies that are not debugged in the same state as before.
    - Use puppy build config with bootloaders (e.g. `xl-dwarf_debug_boot`) on one or more puppies.
    - Recommend breakpoint at the end of `puppy_task_body()` to prevent buddy from resetting the puppy immediately when puppy stops on breakpoint.

See /ProjectOptions.cmake for more information about those cache variables.

#### Running tests
See the detailed testing guide in our [comprehensive testing guide].

[comprehensive testing guide]: tests/unit/README.md

## Flashing Custom Firmware

To install custom firmware, you have to break the appendix on the board. Learn how to in the following article https://help.prusa3d.com/article/zoiw36imrs-flashing-custom-firmware.

## Feedback

- [Feature Requests from Community](https://github.com/prusa3d/Prusa-Firmware-Buddy/labels/feature%20request)

## Credits

- [Marlin](https://marlinfw.org/) - 3D printing core driver
- [Klipper](https://www.klipper3d.org/) - input shaper code based on Klipper

## License

The firmware source code is licensed under the GNU General Public License v3.0 and the graphics and design are licensed under Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0). Fonts are licensed under different license (see [LICENSE](LICENSE.md)).

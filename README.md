# QMK External Userspace — Keychron V1 ANSI Encoder (`filippo_viti`)

Firmware QMK personalizzato per **Keychron V1** (SKU `V1-D3`, USB `3434:0311`, target `keychron/v1/ansi_encoder`, MCU `STM32L432`) progettato per **Fedora Linux (GNOME / Wayland)** con layout di sistema **English (US)** puro e **Compose Key** su `Menu` (`compose:menu`).

## Caratteristiche
- **Accenti italiani via XKB Compose (`KC_APP`) — affidabili su Wayland senza dead keys:**
  - `Fn + A` → `à` / `À`
  - `Fn + E` → `è` / `È`
  - `Fn + [` → `é` / `É`
  - `Fn + I` → `ì` / `Ì`
  - `Fn + O` → `ò` / `Ò`
  - `Fn + U` → `ù` / `Ù`
  - `Fn + 5` → `€`
  - `Fn + 0` → `°`
  - Le maiuscole funzionano con Left o Right `Shift` in qualsiasi ordine (`Shift + Fn + vocale` o `Fn + Shift + vocale`) e con `Caps Lock`.
- **Navigazione:** `Fn + Home` → `End` (`KC_END`).
- **Indicatori LED:**
  - Caps Lock LED rosso `(255, 0, 0)` gestito in `keymap.c` (`rgb_matrix_indicators_advanced_user`) senza modificare il core di `qmk_firmware`.
  - Mappa visiva `Fn` con color coding per categoria (tenendo premuto `Fn`):
    - **Rosso:** accenti e simboli italiani (`A E [ I O U 5 0`)
    - **Viola:** controlli RGB (`Tab Q W R T S D F G Z F5 F6`)
    - **Verde:** media e volume (`F7–F12`)
    - **Ciano:** controlli sistema/schermo (`F1–F4 N`)
    - **Ambra:** navigazione (`Home → End`)
    - **Blu:** eventuali altri tasti aggiunti via VIA/Launcher
  - Default di fabbrica: bianco neutro fisso (`RGB_MATRIX_SOLID_COLOR`, `HUE = 0`, `SAT = 96`).
- **Manopola (Encoder):** Volume Giù/Su + Mute; con `Fn`: Luminosità RGB Giù/Su.
- **LED RGB (salvati in EEPROM):** `Fn + Q` / `Fn + Z` (effetto), `Fn + F` / `Fn + R` (saturazione: `Fn + F` fino a zero per bianco puro), `Fn + W` / `Fn + S` o `Fn + manopola` (luminosità), `Fn + Tab` (on/off).
- **Switch fisico Mac/Win:** entrambi i lati usano lo stesso layout Linux (struttura a 4 layer mantenuta per `VIA_ENABLE = yes` / Keychron Launcher e futura modalità Windows).
- **Build automatiche:** GitHub Actions compila e pubblica automaticamente il `.bin` nelle Releases a ogni push.

## Setup completo su una nuova installazione Fedora Linux

1. **Toolchain ARM e flasher DFU:**
   ```bash
   sudo dnf install git make which arm-none-eabi-gcc-cs arm-none-eabi-newlib dfu-util
   ```

2. **CLI `qmk` isolata via `uv` e clone di `qmk_firmware`:**
   ```bash
   uv tool install --python 3.12 --with pip qmk
   qmk setup
   ```

3. **Regole `udev` QMK (flashing senza `sudo`):**
   ```bash
   sh ~/qmk_firmware/util/install_udev.sh
   ```

4. **Collega questo userspace:**
   ```bash
   git clone https://github.com/filippo-viti/qmk_userspace.git ~/qmk_userspace
   qmk config user.overlay_dir="$HOME/qmk_userspace"
   ```

5. **Attiva la Compose Key su `Menu` in GNOME:**
   ```bash
   gsettings set org.gnome.desktop.input-sources xkb-options "['compose:menu']"
   ```
   *(Oppure via GUI: Impostazioni → Tastiera → Inserimento caratteri speciali → Tasto Compose → Menu).*

## Compilazione e Flashing

```bash
qmk userspace-compile
qmk flash -kb keychron/v1/ansi_encoder -km filippo_viti
```

Per entrare in modalità bootloader **STM32 DFU (`0483:df11`)** dopo aver lanciato `qmk flash`:
- **Bootmagic:** scollega il cavo USB-C, tieni premuto `Esc`, ricollega il cavo per ~1 secondo e rilascia.
- **Hardware (fallback):** scollega il cavo USB-C, sfila la `Spacebar`, tieni premuto il pulsante `RESET` sul PCB mentre ricolleghi il cavo USB-C.

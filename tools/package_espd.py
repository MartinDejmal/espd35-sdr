#!/usr/bin/env python3
"""Package an ESPD35 ESP-IDF build; never connects to or flashes a device."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def revision(path):
    try:
        return subprocess.check_output(
            ['git', '-C', str(path), 'rev-parse', 'HEAD'], text=True
        ).strip()
    except (OSError, subprocess.CalledProcessError):
        return 'unknown'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build-dir', type=Path, default=Path('build'))
    parser.add_argument('--output-dir', type=Path, default=Path('firmware-local'))
    args = parser.parse_args()
    build = args.build_dir.resolve()
    output = args.output_dir.resolve()
    app = build / 'espd35_sdr.bin'
    boot = build / 'bootloader' / 'bootloader.bin'
    table = build / 'partition_table' / 'partition-table.bin'
    for path in (app, boot, table):
        if not path.is_file():
            parser.error(f'Missing build output: {path}')
    if app.stat().st_size > 0xe0000:
        parser.error('Application exceeds the 896 KiB OTA slot')
    output.mkdir(parents=True, exist_ok=True)
    app_out = output / 'espd35-spectrum-v1-app.bin'
    full_out = output / 'espd35-spectrum-v1-full.bin'
    shutil.copyfile(app, app_out)
    with tempfile.TemporaryDirectory(prefix='espd35-package-') as temp:
        blank = Path(temp) / 'blank-nvs-ota.bin'
        blank.write_bytes(b'\xff' * 0x7000)
        subprocess.run([
            sys.executable, '-m', 'esptool', '--chip', 'esp32', 'merge-bin',
            '--output', str(full_out), '--flash-mode', 'dio',
            '--flash-freq', '40m', '--flash-size', '2MB', '--pad-to-size', '2MB',
            '0x1000', str(boot), '0x8000', str(table),
            '0x9000', str(blank), '0x10000', str(app_out),
        ], check=True)
    raw = app.read_bytes()
    marker = b'ESP-SDR-VERSION:'
    embedded = None
    start = raw.find(marker)
    if start >= 0:
        try:
            embedded = json.JSONDecoder().raw_decode(
                raw[start + len(marker):].decode('utf-8', errors='replace')
            )[0]
        except (ValueError, json.JSONDecodeError):
            pass
    records = {}
    for path in (app_out, full_out):
        records[path.name] = {
            'bytes': path.stat().st_size,
            'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
        }
    manifest = {
        'board': 'LaskaKit ESPD-3.5 rev. 1.0',
        'module': 'ESP32-WROOM-32E', 'target': 'esp32',
        'physical_flash_tested_bytes': 16 * 1024 * 1024,
        'firmware_flash_bytes': 2 * 1024 * 1024,
        'full_image_offset': '0x0',
        'source_revision': revision(ROOT), 'embedded_build': embedded,
        'dependencies': {
            name: revision(ROOT / 'components' / name)
            for name in ('esp-dsp', 'LovyanGFX')
        },
        'esp_idf_tested': '5.5.4', 'xtensa_gcc_tested': '14.2.0',
        'packaged_utc': datetime.now(timezone.utc).isoformat(),
        'files': records,
    }
    (output / 'manifest.json').write_text(
        json.dumps(manifest, indent=2) + '\n', encoding='utf-8'
    )
    (output / 'SHA256SUMS').write_text(''.join(
        f'{info["sha256"]}  {name}\n' for name, info in records.items()
    ), encoding='ascii')
    print(f'Firmware and checksums saved to {output}')


if __name__ == '__main__':
    main()

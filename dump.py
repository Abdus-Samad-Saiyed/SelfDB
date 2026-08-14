from pathlib import Path

output_file = Path("all_files.txt")
current_dir = Path(".")

with output_file.open("w", encoding="utf-8") as out:
    for path in sorted(current_dir.iterdir()):
        if path == output_file or not path.is_file():
            continue

        out.write(f"\n{'=' * 80}\n")
        out.write(f"FILE: {path.name}\n")
        out.write(f"{'=' * 80}\n\n")

        try:
            out.write(path.read_text(encoding="utf-8"))
        except UnicodeDecodeError:
            out.write("[Binary/non-UTF-8 file skipped]\n")
        except Exception as e:
            out.write(f"[Could not read file: {e}]\n")

        out.write("\n")

print(f"Dumped files to {output_file}")

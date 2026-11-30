import tkinter as tk
from tkinter import filedialog, messagebox
from PIL import Image
import os

def rgb888_to_rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def generate_video_bin(width_entry, height_entry):
    # Отримуємо та перевіряємо ширину і висоту
    try:
        width = int(width_entry.get())
        height = int(height_entry.get())
        if width <= 0 or height <= 0:
            raise ValueError("Розміри мають бути більшими за 0")
    except ValueError as e:
        messagebox.showerror("Помилка", f"Будь ласка, введіть коректні числа для ширини та висоти.\nДеталі: {e}")
        return

    # Вибираємо зображення
    filepaths = filedialog.askopenfilenames(filetypes=[("Image files", "*.png *.jpg *.bmp"), ("All files", "*.*")])
    if not filepaths:
        return

    # Замість збереження окремого файлу запитуємо лише папку для збереження
    dir_name = filedialog.askdirectory(title="Select folder to save files")
    if not dir_name:
        return

    # Фіксовані назви файлів
    out_file = os.path.join(dir_name, "images.bin")
    count_file_path = os.path.join(dir_name, "ImCount")

    try:
        # Генеруємо .bin файл із фіксованою назвою
        with open(out_file, "wb") as f_out:
            for i, path in enumerate(filepaths, start=1):
                with Image.open(path) as img:
                    img = img.convert("RGB")
                    img = img.resize((width, height), Image.LANCZOS)
                    pixels = list(img.getdata())
                    for (r, g, b) in pixels:
                        val = rgb888_to_rgb565(r, g, b)
                        f_out.write(val.to_bytes(2, byteorder="big"))

        # Створюємо файл ImCount у тій самій папці
        count_str = str(len(filepaths)).ljust(5, 'X')
        with open(count_file_path, "w", encoding="utf-8") as f_count:
            f_count.write(count_str)

        messagebox.showinfo("Done", f"Successfully saved:\n{out_file}\n{count_file_path} ({count_str})")
    except Exception as e:
        messagebox.showerror("Error", f"Cause Error:\n{e}")

root = tk.Tk()
root.title("Generator .bin from images")

tk.Label(root, text="Select images and target folder").pack(padx=10, pady=10)

# Фрейм для введення ширини та висоти
frame_size = tk.Frame(root)
frame_size.pack(pady=5)

tk.Label(frame_size, text="Width:").pack(side=tk.LEFT, padx=2)
entry_width = tk.Entry(frame_size, width=8)
entry_width.insert(0, "128")
entry_width.pack(side=tk.LEFT, padx=5)

tk.Label(frame_size, text="Height:").pack(side=tk.LEFT, padx=2)
entry_height = tk.Entry(frame_size, width=8)
entry_height.insert(0, "160")
entry_height.pack(side=tk.LEFT, padx=5)

# Кнопка запуску процесу
tk.Button(root, text="Select Images & Save", command=lambda: generate_video_bin(entry_width, entry_height)).pack(pady=10)

root.mainloop()
import tkinter as tk
from tkinter import ttk
from tkinter import filedialog, messagebox
from PIL import Image, ImageTk
import os

def rgb888_to_rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def generate_video_bin(width_entry, height_entry, progress_bar, progress_label):
    # Check width and height
    try:
        width = int(width_entry.get())
        height = int(height_entry.get())
        if width <= 0 or height <= 0:
            raise ValueError("The dimensions must be greater than 0")
    except ValueError as e:
        messagebox.showerror(
            "Fail",
            f"Please enter valid numbers for the width and height.\n Details: {e}"
        )
        return
    messagebox.showinfo(
    "Select Images",
    "Please select the images to convert."
    )
    # Chose images
    filepaths = filedialog.askopenfilenames(
        filetypes=[
            ("Image files", "*.png *.jpg *.bmp"),
            ("All files", "*.*")
        ]
    )
    if not filepaths:
        return

    messagebox.showinfo(
        "Images Found",
        f"Found {len(filepaths)} images for conversion.\n\nPlease select the output folder."
    )
    # Request a folder for saving
    dir_name = filedialog.askdirectory(title="Select folder to save files")
    if not dir_name:
        return

    # Fixed file names
    out_file = os.path.join(dir_name, "images.bin")
    count_file_path = os.path.join(dir_name, "ImCount.txt")

    try:
        progress_bar["maximum"] = len(filepaths)
        progress_bar["value"] = 0
        root.update_idletasks()

        # Generate .bin file
        with open(out_file, "wb") as f_out:
            for i, path in enumerate(filepaths, start=1):
                with Image.open(path) as img:
                    img = img.convert("RGB")
                    img = img.resize((width, height), Image.LANCZOS)

                    pixels = list(img.getdata())

                    for (r, g, b) in pixels:
                        val = rgb888_to_rgb565(r, g, b)
                        f_out.write(val.to_bytes(2, byteorder="big"))

                progress_bar["value"] = i

                percent = int((i / len(filepaths)) * 100)
                progress_label.config(text=f"{percent}%")

                root.update_idletasks()

        # Create ImCount file
        count_str = str(len(filepaths)).ljust(5, 'X')

        with open(count_file_path, "w", encoding="utf-8") as f_count:
            f_count.write(count_str)

        progress_bar["value"] = 0

        messagebox.showinfo(
            "Done",
            f"Successfully saved in:\n{out_file}\n{count_file_path} ({len(filepaths)})"
        )

    except Exception as e:
        progress_bar["value"] = 0
        messagebox.showerror("Error", f"Cause Error:\n{e}")

root = tk.Tk()
root.title("Generator .bin from images")

script_dir = os.path.dirname(os.path.abspath(__file__))
bg_path = os.path.join(script_dir, "Background.jpg")

bg_image = Image.open(bg_path)

bg_image = bg_image.resize((700, 300), Image.LANCZOS)

bg_photo = ImageTk.PhotoImage(bg_image)

background_label = tk.Label(root, image=bg_photo, borderwidth=0)
background_label.pack()

window_width = 700
window_height = 550

screen_width = root.winfo_screenwidth()
screen_height = root.winfo_screenheight()

x = (screen_width - window_width) // 2
y = (screen_height - window_height) // 2

root.geometry(f"{window_width}x{window_height}+{x}+{y}")

tk.Label(root, text="Image Generator ver 1.0.0", font=("Arial", 16, "bold")).pack(padx=10, pady=10)

# A text box for entering width and height
frame_size = tk.Frame(root)

progress_bar = ttk.Progressbar(
    root,
    orient="horizontal",
    length=450,
    mode="determinate"
)
progress_bar.pack(pady=10)

progress_label = tk.Label(
    root,
    text="0%",
    font=("Arial", 14, "bold")
)
progress_label.pack()

tk.Label(
    root,
    text="Image Size",
    font=("Arial", 14, "bold")
).pack(pady=(15, 5))

frame_size = tk.Frame(root)
frame_size.pack(pady=5)

tk.Label(frame_size, text="Width:", font=("Arial", 14, "bold")).pack(side=tk.LEFT, padx=5)

entry_width = tk.Entry(frame_size, width=14)
entry_width.insert(0, "128")
entry_width.pack(side=tk.LEFT, padx=5)

tk.Label(frame_size, text="Height:", font=("Arial", 14, "bold")).pack(side=tk.LEFT, padx=5)

entry_height = tk.Entry(frame_size, width=14)
entry_height.insert(0, "160")
entry_height.pack(side=tk.LEFT, padx=5)

# Process Start Button
tk.Button(
    root,
    text="Start",
    font=("Arial", 16, "bold"),
    command=lambda: generate_video_bin(
    entry_width,
    entry_height,
    progress_bar,
    progress_label
    )
).pack(pady=10)

root.mainloop()
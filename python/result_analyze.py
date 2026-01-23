import cv2
import numpy as np
import matplotlib.pyplot as plt
import os
import argparse

def get_file_size_str(filepath):
    """Returns file size in KB string"""
    size_bytes = os.path.getsize(filepath)
    return f"{size_bytes / 1024:.2f} KB"

def get_file_dimensions(filepath):
    """Returns dimensions of image"""
    img = cv2.imread(filepath)
    height, width, channels = img.shape
    return f"{width}x{height}"

def calculate_metrics(original_path, compressed_path):
    # Load Images
    img_orig = cv2.imread(original_path, cv2.IMREAD_GRAYSCALE)
    img_comp = cv2.imread(compressed_path, cv2.IMREAD_GRAYSCALE)

    if img_orig is None or img_comp is None:
        print("Error: Could not open images.")
        return

    # Resize if necessary (Safety check for padding)
    if img_orig.shape != img_comp.shape:
        img_comp = cv2.resize(img_comp, (img_orig.shape[1], img_orig.shape[0]))

    orig_bytes = os.path.getsize(original_path)
    comp_bytes = os.path.getsize(compressed_path)

    # Space Saved = (1 - (Compressed / Original)) * 100
    space_saved = (1 - (comp_bytes / orig_bytes)) * 100

    # Ratio = Original / Compressed
    if comp_bytes > 0:
        ratio = orig_bytes / comp_bytes
    else:
        ratio = 0

    diff = img_orig.astype("float") - img_comp.astype("float")
    mse = np.mean(diff ** 2)

    if mse == 0:
        psnr = 100
    else:
        psnr = 10 * np.log10((255.0 ** 2) / mse)

    print("="*50)
    print("          IMAGE ANALYSIS REPORT")
    print("="*50)
    print(f"Original File:   {original_path}")
    print(f"Compressed File: {compressed_path}")
    print("-" * 50)
    print(f"Original Size:   {get_file_size_str(original_path)}")
    print(f"Compressed Size: {get_file_size_str(compressed_path)}")
    print("-" * 50)
    print(f"Original dimensions:   {get_file_dimensions(original_path)}")
    print(f"Compressed dimensions: {get_file_dimensions(compressed_path)}")
    print("-" * 50)
    print(f"Compression Ratio:  {ratio:.2f}:1")
    print(f"Space Saved:        {space_saved:.2f}%")
    print("-" * 50)
    print(f"MSE (Error):        {mse:.2f}")
    print(f"PSNR (Quality):     {psnr:.2f} dB")
    print("="*50)

    plt.figure(figsize=(15, 6))

    plt.subplot(1, 3, 1)
    plt.imshow(img_orig, cmap='gray', vmin=0, vmax=255)
    plt.title(f"Original Image\n{get_file_size_str(original_path)}\n{get_file_dimensions(original_path)}", fontsize=11)
    plt.axis('off')

    plt.subplot(1, 3, 2)
    plt.imshow(img_comp, cmap='gray', vmin=0, vmax=255)
    plt.title(f"Decompressed\n{get_file_size_str(compressed_path)}", fontsize=11)
    plt.axis('off')

    abs_diff = cv2.absdiff(img_orig, img_comp)
    plt.subplot(1, 3, 3)
    plt.imshow(abs_diff, cmap='hot')
    plt.title(f"Difference Map\nMSE: {mse:.2f}", fontsize=11)
    plt.axis('off')

    plt.tight_layout()
    plt.show()

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("original", help="Path to original BMP")
    parser.add_argument("compressed", help="Path to compressed JPG")
    args = parser.parse_args()

    calculate_metrics(args.original, args.compressed)

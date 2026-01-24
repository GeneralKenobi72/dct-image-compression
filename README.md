# DCT Image Compression

Image compression using Discrete Cosine Transform on the ADSP-21489 platform.

This project implements **grayscale** image compression. The algorithm is based on the JPEG compression standard.

## Compression Steps
- Loading the RGB image and converting it to grayscale.
- Centering pixels around zero (Level shifting).
- Image partitioning (splitting into 8x8 blocks).
- Applying the Discrete Cosine Transform (DCT) on each block.
- Quantization.
- Zig-Zag scanning.
- DC and AC component coding.
- Entropy coding (Huffman algorithm).
- Serialization (bitstream generation/JPEG creation).

The input RGB image is expected to be in **.bmp** format, specifically a 24-bit Bitmap.

This project provides two implementations of this algorithm:
1.  **PC Version:** Located in the `pc` directory, meant to be run on a standard computer.
2.  **DSP Version:** Located in the `sharc-adsp-21489` directory, meant to be run on the ADSP-21489 development board.

In addition to the compression steps listed above, the ADSP version includes a visual **progress bar** utilizing the 8 LEDs located on the development board.

## How to Run

### PC Version
Navigate to the `pc` directory and run the following command:
```bash
make
```
If you want to run the debug configuration, use:
```bash
make debug
```
and then run the program with:
```
./obj/dct-image-compression
```
### SHARC ADSP-21489 Version
1. Open **CrossCore Embedded Studio (CCES)**.
2. Go to `File` -> `Import` -> `Existing Projects into Workspace`.
3. Browse to the location where you downloaded this project and select the `sharc-adsp-21489` directory.
4. Build the project.
5. **Important:** Copy the `.bmp` images from the `assets` directory into either the `sharc-adsp-21489/Debug/` or `sharc-adsp-21489/Release/` directory, depending on the active build configuration.
6. Run the program.

**Note:** If you wish to test different images on the ADSP version, be mindful of image dimensions. Due to memory constraints, the maximum tested size is **170x113**.

## Analyzing Results
The `python/result_analyze.py` script analyzes the quality of the compression by calculating the MSE (Mean Squared Error) and displaying an error map. You can run it on your PC using the following command:

```bash
python3 python/result_analyze.py input.bmp output.jpeg
```

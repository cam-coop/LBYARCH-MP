# Grayscale int-to-double converter (C + x86-64)

**Members:** Althea Leanne dela Cruz, Anne Camille Samonte

## Description
The function imgCvtGrayIntToDouble() converts uint8 pixels to doubles using the formula f = i / 255,
written in x86-64 assembly with scalar SIMD instructions (cvtsi2sd, divsd, movsd).
C handles the collection of inputs, memory allocation, printing of outputs, and timing.

A C version of the same conversion (`imgCvtGrayIntToDoubleC`) is included so the timings can be compared.

## How to build and run
**Requirements:** Visual Studio (18.12.1) with the C++ desktop workload, and NASM (version 3.02rc13) installed and added to the system PATH.

1. Clone the repository.
2. Open `lbyarch-mp.slnx` in Visual Studio.
3. Set the configuration to **Release** and the platform to **x64**.
4. Press **Run** and Visual Studio assembles `imgCvtGrayIntToDouble.asm` with NASM (custom build step: `nasm -f win64 "%(FullPath)" -o "$(IntDir)%(Filename).obj"`),
   compiles `main.c`, links both, and runs the program.
5. Enter the height, width, and then the pixel values (0-255) line by line. Separate pixel values with spaces. The program prints the converted output, a table of the first 10 pixel conversions, and the correctness check result, then runs the timed tests for assembly and C for 10x10, 100x100, and 1000x1000 images using random pixel values.

## Output and correctness check
![output](screenshot_of_output.webp)

## Execution times (Release x64)
Tested on: 13th Gen Intel Core i7-13650HX

## Execution times (Release x64)
Tested on: 13th Gen Intel Core i7-13650HX

| Size        | Runs   | Asm avg (ms) | C avg (ms) |
|-------------|--------|--------------|------------|
| 10 x 10     | 300000 | 0.000440     | 0.000047   |
| 100 x 100   | 3000   | 0.038667     | 0.004333   |
| 1000 x 1000 | 30     | 4.033333     | 0.466667   |

## Analysis
To time each function, we called it in a loop from C and divided the total time by the number of calls. Every image size was run at least 30 times: 300,000 runs for 10x10, 3,000 for 100x100, and 30 for 1000x1000. That adds up to roughly 0.12 seconds of running time per test for the assembly version. We also made one untimed call first as a warm-up. We ran the smaller images many more times than 30 because clock() has limited resolution, and a single 10x10 conversion is too quick to measure on its own.

The assembly results scale approximately linearly with image size. It works out to about 4.4 ns per pixel for 10x10, 3.9 ns for 100x100, and 4.0 ns for 1000x1000. This is expected, since the function performs the same operations on every pixel: loading the byte, converting it to a double, dividing by 255, and storing the result. Execution time therefore increases in proportion to the number of pixels.

Most of the per-pixel cost most likely comes from the `divsd` instruction, because division is considerably slower than most other scalar floating-point instructions. Although the 1000x1000 image is much larger, with approximately 1 MB of input and 8 MB of output, its per-pixel time remained nearly unchanged compared to the smaller sizes. This suggests that memory access is not the primary bottleneck.

When we compared the C and assembly implementations, the C implementation ended up about 9 times faster at every image size, at around 0.4 to 0.5 ns per pixel versus about 4 ns for the assembly. Our guess is that the compiler optimized the C loop in Release mode, probably by vectorizing it so it converts and divides several pixels per instruction. Our assembly only uses scalar instructions, so it does one pixel at a time. Both versions scaled linearly with image size and passed the correctness check at every size.

## Videos
https://drive.google.com/file/d/1FHsyLjNJsyjKnccUcnCnm_VWxbKaLbJX/view?usp=sharing
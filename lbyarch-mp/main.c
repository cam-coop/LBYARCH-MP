#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define TOLERANCE 1e-6

extern void imgCvtGrayIntToDouble(int height, int width, unsigned char* in, double* out);

// c version of the conversion, used to compare against the asm one
// noinline so the compiler doesn't optimize away the repeated calls when timing
__declspec(noinline)
void imgCvtGrayIntToDoubleC(int height, int width, unsigned char* in, double* out) {
	int total = height * width;
	// every pixel is just input/255
	for (int k = 0; k < total; k++) {
		out[k] = in[k] / 255.0;
	}
}

int checkAnswer(int height, int width, unsigned char* input, double* output) {
	int total = height * width;
	// every pixel should have an output of input/255
	for (int k = 0; k < total; k++) {
		double expected = input[k] / 255.0;
		double difference = fabs(output[k] - expected);

		if (difference > TOLERANCE) {
			printf("Wrong at pixel %d: outputted %f, expected %f\n", k, output[k], expected);
			return 0;
		}
	}
	return 1;
}

// times any version of the conversion and returns the average ms per run
double timeFunction(void (*fn)(int, int, unsigned char*, double*),
                    int height, int width, unsigned char* in, double* out, int repeats) {
	// do a first call
	fn(height, width, in, out);

	// all runs
	clock_t start = clock();
	for (int run = 0; run < repeats; run++) {
		fn(height, width, in, out);
	}
	clock_t end = clock();

	double convertMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
	return convertMs / repeats;
}

// generate random pixels and time both the asm and c versions
void timedTest(int height, int width) {
	int total = height * width;
	int repeats = 30 * (1000000 / total); // add more runs for small images

	unsigned char* input = malloc(total * sizeof(unsigned char));
	double* outAsm = malloc(total * sizeof(double));
	double* outC = malloc(total * sizeof(double));
	if (input == NULL || outAsm == NULL || outC == NULL) {
		printf("Error in memory allocation\n");
		free(input);
		free(outAsm);
		free(outC);
		return;
	}

	// fill the image
	for (int k = 0; k < total; k++) {
		input[k] = (unsigned char)(rand() % 256);
	}

	// time the asm version, then the c version on the same input
	double asmMs = timeFunction(imgCvtGrayIntToDouble, height, width, input, outAsm, repeats);
	double cMs = timeFunction(imgCvtGrayIntToDoubleC, height, width, input, outC, repeats);

	// print both results and check that both are correct
	printf("Size %d x %d | %d runs | asm: %.6f ms (%s) | C: %.6f ms (%s)\n",
		height, width, repeats,
		asmMs, checkAnswer(height, width, input, outAsm) ? "PASSED" : "FAILED",
		cMs, checkAnswer(height, width, input, outC) ? "PASSED" : "FAILED");

	free(input);
	free(outAsm);
	free(outC);
}

int main() {
	int height, width;

	printf("Enter Height: ");
	scanf_s("%d", &height);
	printf("Enter Width: ");
	scanf_s("%d", &width);

	// error check
	if (height <= 0 || width <= 0) {
		printf("Invalid size\n");
		return 1;
	}

	// store input in unsigned char to match the pixel's range
	unsigned char* input = malloc(height * width * sizeof(unsigned char));
	double* output = malloc(height * width * sizeof(double));
	if (input == NULL || output == NULL) {
		printf("Error in memory allocation\n");
		free(input);
		free(output);
		return 1;
	}

	printf("Enter pixel values line per line (0-255):\n");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			int temp;
			do {
				scanf_s("%d", &temp);
				if (temp < 0 || temp > 255) {
					printf("Value must be 0-255, input again: ");
				}
			} while (temp < 0 || temp > 255);

			input[i * width + j] = (unsigned char)temp;
		}
	}

	imgCvtGrayIntToDouble(height, width, input, output);

	// print the whole matrix only for small images
	if (height * width <= 16) {
		printf("\nOutput:\n");
		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				printf("%.2f ", output[i * width + j]);
			}
			printf("\n");
		}
	}

	// display the first 10 input and output pixel values
	printf("\nFirst 10 Pixel Conversion Results:\n");
	printf("%-15s %-15s %-15s\n", "Pixel Index", "Input", "Output");

	int displayCount = (height * width < 10) ? height * width : 10;

	for (int k = 0; k < displayCount; k++) {
		printf("%-15d %-15u %-15.6f\n", k, input[k], output[k]);
	}

	if (checkAnswer(height, width, input, output) == 1)
	{
		printf("Correctness check: PASSED\n");
	}
	else {
		printf("Correctness check: FAILED\n");
	}

	printf("\nTIMED TESTS\n");
	timedTest(10, 10);
	timedTest(100, 100);
	timedTest(1000, 1000);

	free(input);
	free(output);

	return 0;
}

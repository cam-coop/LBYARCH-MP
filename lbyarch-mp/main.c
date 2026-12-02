#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define TOLERANCE 1e-6

extern void imgCvtGrayIntToDouble(int height, int width, unsigned char* in, double* out);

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

// generate random pixels and time them  to at least 30 times
void timedTest(int height, int width) {
	int total = height * width;
	int TotalRunCount = 30;
	int repeats = TotalRunCount * (1000000 / total); // add more runs for small images

	unsigned char* input = malloc(total * sizeof(unsigned char));
	double* output = malloc(total * sizeof(double));
	if (input == NULL || output == NULL) {
		printf("Error in memory allocation\n");
		free(input);
		free(output);
		return;
	}

	// fill the image
	for (int k = 0; k < total; k++) {
		input[k] = (unsigned char)(rand() % 256);
	}

	// do a first call
	imgCvtGrayIntToDouble(height, width, input, output);

	// all runs
	clock_t start = clock();
	for (int run = 0; run < repeats; run++) {
		imgCvtGrayIntToDouble(height, width, input, output);
	}
	clock_t end = clock();

	clock_t elapsedTicks = end - start;
	double convertSec = (double)elapsedTicks / CLOCKS_PER_SEC;
	double convertMs = convertSec * 1000.0;

	double average = convertMs / repeats;

	printf("Size %d x %d | average of %d runs: %.6f ms | ", height, width, repeats, average);

	if (checkAnswer(height, width, input, output) == 1) {
		printf("Correctness: PASSED\n");
	}
	else {
		printf("Correctness: FAILED\n");
	}

	free(input);
	free(output);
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

	// print output
	printf("\nOutput:\n");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", output[i * width + j]);
		}
		printf("\n");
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

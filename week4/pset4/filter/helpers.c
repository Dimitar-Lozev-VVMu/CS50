
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "helpers.h"


int colAvg2(int k, int m, int height, int width,
            RGBTRIPLE image[height][width], char color);

bool pixelOnEdgeValid(int i, int j, int height, int width);


void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int greyAverage = round((image[i][j].rgbtRed +
                                     image[i][j].rgbtGreen +
                                     image[i][j].rgbtBlue) / 3.0);

            image[i][j].rgbtRed = greyAverage;
            image[i][j].rgbtGreen = greyAverage;
            image[i][j].rgbtBlue = greyAverage;
        }
    }
}


void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int originalRed = image[i][j].rgbtRed;
            int originalGreen = image[i][j].rgbtGreen;
            int originalBlue = image[i][j].rgbtBlue;

            int sepiaRed = round(.393 * originalRed +
                                 .769 * originalGreen +
                                 .189 * originalBlue);

            int sepiaGreen = round(.349 * originalRed +
                                   .686 * originalGreen +
                                   .168 * originalBlue);

            int sepiaBlue = round(.272 * originalRed +
                                  .534 * originalGreen +
                                  .131 * originalBlue);

            if (sepiaRed > 255)
                sepiaRed = 255;

            if (sepiaGreen > 255)
                sepiaGreen = 255;

            if (sepiaBlue > 255)
                sepiaBlue = 255;

            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
}


void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE buffer = image[i][j];

            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = buffer;
        }
    }
}


void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE (*imageRaw)[width] = calloc(height, sizeof(*imageRaw));

    if (imageRaw == NULL)
    {
        fprintf(stderr, "Not enough memory to store image.\n");
        return;
    }

   
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            imageRaw[i][j] = image[i][j];
        }
    }

  
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int redAverage = colAvg2(i, j, height, width, imageRaw, 'r');
            int greenAverage = colAvg2(i, j, height, width, imageRaw, 'g');
            int blueAverage = colAvg2(i, j, height, width, imageRaw, 'b');

            image[i][j].rgbtRed = redAverage;
            image[i][j].rgbtGreen = greenAverage;
            image[i][j].rgbtBlue = blueAverage;
        }
    }

    free(imageRaw);
}

int colAvg2(int k, int m, int height, int width,
            RGBTRIPLE image[height][width], char color)
{
    int sum = 0;
    int counter = 0;

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            int row = k + i;
            int col = m + j;

            if (pixelOnEdgeValid(row, col, height, width))
            {
                switch (color)
                {
                    case 'r':
                        sum += image[row][col].rgbtRed;
                        break;

                    case 'g':
                        sum += image[row][col].rgbtGreen;
                        break;

                    case 'b':
                        sum += image[row][col].rgbtBlue;
                        break;
                }

                counter++;
            }
        }
    }

    return round(sum / (float) counter);
}


bool pixelOnEdgeValid(int i, int j, int height, int width)
{
    return !(i < 0 || j < 0 || i >= height || j >= width);
}

#include <iostream>
#include <sstream>
#include <fstream>
#include <cmath>
#include "functions.h"

using namespace std;

void initializeImage(Pixel image[][MAX_HEIGHT]) {
  // iterate through columns
  for (unsigned int col = 0; col < MAX_WIDTH; col++) {
    // iterate through rows
    for (unsigned int row = 0; row < MAX_HEIGHT; row++) {
      // initialize pixel
      image[col][row] = {0, 0, 0};
    }
  }
}

void loadImage(string filename, Pixel image[][MAX_HEIGHT], unsigned int& width, unsigned int& height) {
  // TODO: implement image loading
  fstream imageFile;

  imageFile.open(filename);

  if (!imageFile.is_open()) {
    throw std::runtime_error("Failed to open " + filename);
  }
  string filetype;
  imageFile >> filetype;
  if (filetype != "P3" && filetype != "p3") {
    throw std::runtime_error("Invalid type " + filetype);
  }
  int imgWidth;
  int imgHeight;
  int maxW = MAX_WIDTH;
  int maxH = MAX_HEIGHT;
  imageFile >> imgWidth;
  imageFile >> imgHeight;
  if (imgWidth > maxW || imgHeight > maxH || imgWidth < 0 || imgHeight < 0) {
    throw std::runtime_error("Invalid dimensions");
  }

  width = imgWidth;
  height = imgHeight;
  short red;
  short green;
  short blue;

  string something;
  imageFile >> something;

  for (int i = 0; i < imgHeight; ++i) {
    for (int j = 0; j < imgWidth; ++j) {
      imageFile >> red;
      if (imageFile.eof()) {
        throw std::runtime_error("Invalid color value");
      }
      imageFile >> green;
      if (imageFile.eof()) {
        throw std::runtime_error("Invalid color value");
      }
      imageFile >> blue;
      if (red > 255 || green > 255 || blue > 255 || red < 0 || blue < 0 || green < 0) {
        throw std::runtime_error("Invalid color value");
      }
      image[j][i] = {red, green, blue};
    }
  }
  string somethingElse;
  getline(imageFile, somethingElse);
  for (int i = 0; i < somethingElse.length(); ++i) {
    if (somethingElse[i] != '-' && somethingElse[i] != ' ' && somethingElse[i] != '\0' && somethingElse[i] != '\n') {
      throw std::runtime_error("Too many values");
    } 
  }
  getline(imageFile, somethingElse);
  for (int i = 0; i < somethingElse.length(); ++i) {
    if (somethingElse[i] != '-' && somethingElse[i] != ' ' && somethingElse[i] != '\0' && somethingElse[i] != '\n') {
      throw std::runtime_error("Too many values");
    } 
  }
  if (!imageFile.eof()) {
    throw std::runtime_error("Too many values");
  }

  imageFile.close();
}


void outputImage(string filename, Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height) {
  // TODO: implement writing image to file
  ofstream imageFile;

  imageFile.open(filename);
  if (!imageFile.is_open()) {
    throw std::runtime_error("Failed to open " + filename);
  }
  imageFile << "P3" << endl;
  imageFile << width << " " << height << endl;
  imageFile << 255 << endl;
  for (unsigned int i = 0; i < height; ++i) {
    for (unsigned int j = 0; j < width; ++j) {
      imageFile << image[j][i].r << " " << image[j][i].g << " " << image[j][i].b << " ";
    }
    imageFile << endl;
  }
  imageFile.close();
}

double map_coordinates(unsigned int source_dimension, unsigned int target_dimension, unsigned int pixel_coordinate){
  // TODO: implement mapping function.
  double coordinate;
  coordinate = ((source_dimension - 1.0) / (target_dimension - 1.0)) * pixel_coordinate;
  return coordinate;
  
}

Pixel bilinear_interpolation(Pixel image[][MAX_HEIGHT], unsigned int width, unsigned int height, double x, double y) {
  // TODO: Implement bilinear interpolation
  Pixel result = {};
  unsigned int x_ceil = std::ceil(x);
  unsigned int y_ceil = std::ceil(y);
  unsigned int x_floor = std::floor(x);
  unsigned int y_floor = std::floor(y);
  if (x_floor == x){
    if (x_ceil < width) {
      x_ceil += 1;
    } else if (x_floor > 0) {
      x_floor -= 1;
    }
  }
  if (y_floor == y) {
    if (y_ceil < height) {
      y_ceil += 1;
    } else if (y_floor > 0) {
      y_floor -= 1;
    }
  }
  int P1;
  int P2;
  int P3;
  int P4;
  for (int i = 0; i < 3; ++i) {
    if (i == 0) {
      P1 = image[x_floor][y_floor].r;
      P2 = image[x_ceil][y_floor].r;
      P3 = image[x_floor][y_ceil].r;
      P4 = image[x_ceil][y_ceil].r;
      double I1 = (x - x_floor) * P2 + (x_ceil - x) * P1;
      double I2 = (x - x_floor) * P4 + (x_ceil - x) * P3;
      double finalNum = (y_ceil - y) * I1 + (y - y_floor) * I2;
      int roundedNum = std::round(finalNum);
      result.r = roundedNum;
    } else if (i == 1) {
      P1 = image[x_floor][y_floor].g;
      P2 = image[x_ceil][y_floor].g;
      P3 = image[x_floor][y_ceil].g;
      P4 = image[x_ceil][y_ceil].g;
      double I1 = (x - x_floor) * P2 + (x_ceil - x) * P1;
      double I2 = (x - x_floor) * P4 + (x_ceil - x) * P3;
      double finalNum = (y_ceil - y) * I1 + (y - y_floor) * I2;
      int roundedNum = std::round(finalNum);
      result.g = roundedNum;
    } else if (i == 2) {
      P1 = image[x_floor][y_floor].b;
      P2 = image[x_ceil][y_floor].b;
      P3 = image[x_floor][y_ceil].b;
      P4 = image[x_ceil][y_ceil].b;
      double I1 = (x - x_floor) * P2 + (x_ceil - x) * P1;
      double I2 = (x - x_floor) * P4 + (x_ceil - x) * P3;
      double finalNum = (y_ceil - y) * I1 + (y - y_floor) * I2;
      int roundedNum = std::round(finalNum);
      result.b = roundedNum;
    }
  }
  return result;
}

void scale_image(Pixel sourceImage[][MAX_HEIGHT], unsigned int sourceWidth, unsigned int sourceHeight,
                   Pixel targetImage[][MAX_HEIGHT], unsigned int targetWidth, unsigned int targetHeight){
  // TODO: add loops to calculate scaled images
  for (unsigned int i = 0; i < targetWidth; ++i) {
    for (unsigned int j = 0; j < targetHeight; ++j) {
      double x = map_coordinates(sourceWidth, targetWidth, i);
      double y = map_coordinates(sourceHeight, targetHeight, j);
      Pixel newPix = bilinear_interpolation(sourceImage, sourceWidth, sourceHeight, x, y);
      targetImage[i][j] = newPix;
    }
  }
}
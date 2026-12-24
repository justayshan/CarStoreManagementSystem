#ifndef FILE_H
#define FILE_H

#include "car.h"

// saves all cars to file
void saveCars(const Car *cars, int count, const char *filename);

// loads cars from a file using dynamic memory 
void loadCars(Car **cars, int *count, const char *filename);

#endif
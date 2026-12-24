
#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "car.h"

// Add a new car to the array (1ci function)
void addCar(Car **cars, int *count);

// Display all stored cars (2ci function)
void displayAllCars(const Car *cars, int count);

// search cars by different attributes (3ci function)
void searchCars(const Car *cars, int count);

// filter cars using multiple conditions (4ci function)
void filterCars(const Car *cars, int count);

// edit car information using its ID (5ci function)
void editCar(Car *cars, int count); 

// delete a car using its ID (6ci function)
void deleteCar(Car **cars, int *count);

// sort cars by a selected attribute (7ci function)
void sortCars(Car *cars, int count); 

// display the total number of cars (8ci function)
void showCarCount(int count); 

#endif

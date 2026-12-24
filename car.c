/*
The file contains functions for entering and displaying car info 
*/
#include <stdio.h>
#include "car.h"

void inputCar(Car *car) //get info about car
{
    printf("Enter car ID: ");
    scanf("%d", &car->id);

    printf("Enter brand: ");
    scanf("%29s", car->brand);

    printf("Enter model: ");
    scanf("%29s", car->model);

    printf("Enter year: ");
    scanf("%d", &car->year);

    printf("Enter price: ");
    scanf("%lf", &car->price);

    printf("Enter mileage: ");
    scanf("%d", &car->mileage);

    printf("Fuel Type (0-Petrol, 1-Diesel, 2-Hybrid, 3-Electric): ");
    scanf("%d", (int *)&car->fuel);

    printf("Transmission (0-Manual, 1-Automatic): ");
    scanf("%d", (int *)&car->transmission);

    printf("Condition (0-New, 1-Used): ");
    scanf("%d", (int *)&car->condition);

    printf("Engine capacity: ");
    scanf("%lf", &car->engine.capacity);

    printf("Horsepower: ");
    scanf("%d", &car->engine.horsepower);
}

void displayCar(const Car *car) //rest info abour car
{
    printf("\n--- CAR INFORMATION ---\n");

    printf("ID: %d\n", car->id);
    printf("Brand: %s\n", car->brand);
    printf("Model: %s\n", car->model);
    printf("Year: %d\n", car->year);
    printf("Price: %.2f\n", car->price);
    printf("Mileage: %d\n", car->mileage);

    printf("Fuel Type: %d\n", car->fuel);
    printf("Transmission: %d\n", car->transmission);
    printf("Condition: %d\n", car->condition);

    printf("Engine Capacity: %.1f\n", car->engine.capacity);
    printf("Horsepower: %d\n", car->engine.horsepower);
}

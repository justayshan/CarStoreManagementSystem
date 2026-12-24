/*
This file contains the main car operations
users can add, search, filter, edit, delete and sort cars.
it also includes the function for counting cars.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operations.h"
#include "car.h"

void addCar(Car **cars, int *count)
{
    //increase the array size by one
    Car *temp = realloc(*cars, (*count + 1) * sizeof(Car));

    if (temp == NULL) // check if memory allocation failed
    {
        printf("Memory allocation failed!\n");
        return;
    }
      
    //uptading the orig array pointer
    *cars = temp;
     
    //get info about the new car
    inputCar(&(*cars)[*count]);

    (*count)++;

    printf("Car added successfully!\n");
}

//2ci function
void displayAllCars(const Car *cars, int count)
{
    if (count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        displayCar(&cars[i]);
    }
}

//3cu function
void searchCars(const Car *cars, int count)
{
    int choice;
    int found = 0;

    if (count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    printf("\n--- SEARCH CARS ---\n");
    printf("1. ID\n");
    printf("2. Brand\n");
    printf("3. Model\n");
    printf("4. Year\n");
    printf("5. Price\n");
    printf("6. Mileage\n");
    printf("7. Fuel Type\n");
    printf("8. Transmission\n");
    printf("9. Condition\n");
    printf("10. Engine Capacity\n");
    printf("11. Horsepower\n");

    printf("Choose search option: ");
    if (scanf("%d", &choice) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    int id, year, mileage, fuel, transmission, condition, horsepower;
    double price, capacity;
    char brand[30], model[30];

    switch (choice)
    {
        case 1:
            printf("Enter ID: ");
            if (scanf("%d", &id) != 1) return;
            break;
        case 2:
            printf("Enter brand: ");
            if (scanf("%29s", brand) != 1) return;
            break;
        case 3:
            printf("Enter model: ");
            if (scanf("%29s", model) != 1) return;
            break;
        case 4:
            printf("Enter year: ");
            if (scanf("%d", &year) != 1) return;
            break;
        case 5:
            printf("Enter price: ");
            if (scanf("%lf", &price) != 1) return;
            break;
        case 6:
            printf("Enter mileage: ");
            if (scanf("%d", &mileage) != 1) return;
            break;
        case 7:
            printf("Fuel (0-Petrol, 1-Diesel, 2-Hybrid, 3-Electric): ");
            if (scanf("%d", &fuel) != 1) return;
            break;
        case 8:
            printf("Transmission (0-Manual, 1-Automatic): ");
            if (scanf("%d", &transmission) != 1) return;
            break;
        case 9:
            printf("Condition (0-New, 1-Used): ");
            if (scanf("%d", &condition) != 1) return;
            break;
        case 10:
            printf("Enter engine capacity: ");
            if (scanf("%lf", &capacity) != 1) return;
            break;
        case 11:
            printf("Enter horsepower: ");
            if (scanf("%d", &horsepower) != 1) return;
            break;
        default:
            printf("Invalid search option!\n");
            return;
    }

    for (int i = 0; i < count; i++)
    {
        int match = 0;

        switch (choice)
        {
            case 1: match = (cars[i].id == id); break;
            case 2: match = (strcmp(cars[i].brand, brand) == 0); break;
            case 3: match = (strcmp(cars[i].model, model) == 0); break;
            case 4: match = (cars[i].year == year); break;
            case 5: match = (cars[i].price == price); break;
            case 6: match = (cars[i].mileage == mileage); break;
            case 7: match = (cars[i].fuel == fuel); break;
            case 8: match = (cars[i].transmission == transmission); break;
            case 9: match = (cars[i].condition == condition); break;
            case 10: match = (cars[i].engine.capacity == capacity); break;
            case 11: match = (cars[i].engine.horsepower == horsepower); break;
        }

        if (match)
        {
            displayCar(&cars[i]);
            found++;
        }
    }

    printf("Found cars: %d\n", found);
}


//4cu function

void filterCars(const Car *cars, int count)
{
    int minYear, maxYear;
    double maxPrice;
    int fuel, transmission;
    int found = 0;

    if (count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    printf("\n--- FILTER CARS ---\n");

    printf("Enter minimum year (0 to skip): ");
    if (scanf("%d", &minYear) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    printf("Enter maximum year (0 to skip): ");
    if (scanf("%d", &maxYear) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    printf("Enter maximum price (0 to skip): ");
    if (scanf("%lf", &maxPrice) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    printf("Fuel type (0-Petrol, 1-Diesel, 2-Hybrid, 3-Electric, -1 to skip): ");
    if (scanf("%d", &fuel) != 1 || fuel < -1 || fuel > 3)
    {
        printf("Invalid fuel type!\n");
        return;
    }

    printf("Transmission (0-Manual, 1-Automatic, -1 to skip): ");
    if (scanf("%d", &transmission) != 1 ||
        transmission < -1 || transmission > 1)
    {
        printf("Invalid transmission!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        int match = 1;

        if (minYear != 0 && cars[i].year < minYear)
            match = 0;

        if (maxYear != 0 && cars[i].year > maxYear)
            match = 0;

        if (maxPrice != 0 && cars[i].price > maxPrice)
            match = 0;

        if (fuel != -1 && cars[i].fuel != fuel)
            match = 0;

        if (transmission != -1 &&
            cars[i].transmission != transmission)
            match = 0;

        if (match)
        {
            displayCar(&cars[i]);
            found++;
        }
    }

    printf("\nMatching cars: %d\n", found);
}


//5ci function
void editCar(Car *cars, int count)
{
    int id;
    int found = 0;

    if (count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    printf("Enter the ID of the car you want to edit: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        if (cars[i].id == id)
        {
            found = 1;

            printf("\nCar found. Enter new information:\n");

            inputCar(&cars[i]);

            // Keep the original ID unchanged
            cars[i].id = id;

            printf("Car updated successfully!\n");
            break;
        }
    }

    if (!found)
    {
        printf("Car with ID %d does not exist.\n", id);
    }
}

//6ci function
void deleteCar(Car **cars, int *count)
{
    int id;
    int found = 0;

    if (*count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    printf("Enter the ID of the car you want to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid input!\n");
        return;
    }

    for (int i = 0; i < *count; i++)
    {
        if ((*cars)[i].id == id)
        {
            found = 1;

            // Shift the remaining cars one position to the left
            for (int j = i; j < *count - 1; j++)
            {
                (*cars)[j] = (*cars)[j + 1];
            }

            (*count)--;

            // Reduce the allocated memory
           if (*count == 0)
        {
             free(*cars);
              *cars = NULL;
         }
else
{
    Car *temp = realloc(*cars, (*count) * sizeof(Car));

    if (temp != NULL)
    {
        *cars = temp;
    }
}

            printf("Car deleted successfully!\n");
            break;
        }
    }

    if (!found)
    {
        printf("Car with ID %d does not exist.\n", id);
    }
}


//7ci function
void sortCars(Car *cars, int count)
{
    int choice;

    if (count == 0)
    {
        printf("No cars available.\n");
        return;
    }

    printf("\n--- SORT CARS ---\n");
    printf("1. ID\n");
    printf("2. Brand\n");
    printf("3. Model\n");
    printf("4. Year\n");
    printf("5. Price\n");
    printf("6. Mileage\n");
    printf("7. Fuel Type\n");
    printf("8. Transmission\n");
    printf("9. Condition\n");
    printf("10. Engine Capacity\n");
    printf("11. Horsepower\n");

    printf("Choose sorting option: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 11)
    {
        printf("Invalid choice!\n");
        return;
    }

    // Bubble sort algorithm
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            int swap = 0;

            switch (choice)
            {
                case 1:
                    swap = cars[j].id > cars[j + 1].id;
                    break;

                case 2:
                    swap = strcmp(cars[j].brand, cars[j + 1].brand) > 0;
                    break;

                case 3:
                    swap = strcmp(cars[j].model, cars[j + 1].model) > 0;
                    break;

                case 4:
                    swap = cars[j].year > cars[j + 1].year;
                    break;

                case 5:
                    swap = cars[j].price > cars[j + 1].price;
                    break;

                case 6:
                    swap = cars[j].mileage > cars[j + 1].mileage;
                    break;

                case 7:
                    swap = cars[j].fuel > cars[j + 1].fuel;
                    break;

                case 8:
                    swap = cars[j].transmission > cars[j + 1].transmission;
                    break;

                case 9:
                    swap = cars[j].condition > cars[j + 1].condition;
                    break;

                case 10:
                    swap = cars[j].engine.capacity > cars[j + 1].engine.capacity;
                    break;

                case 11:
                    swap = cars[j].engine.horsepower > cars[j + 1].engine.horsepower;
                    break;
            }

            if (swap)
            {
                Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }

    printf("Cars sorted successfully!\n");
    displayAllCars(cars, count);
}


//8ci function
void showCarCount(int count)
{
    printf("\nTotal number of cars: %d\n", count);
}



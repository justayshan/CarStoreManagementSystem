/*
This file handles file operations.
it saves car info to a file and loads it whenthe program starts
*/
 
#include <stdio.h>
#include <stdlib.h>
#include "file.h"

void saveCars(const Car *cars, int count, const char *filename)
{
    // open the file in write mode
    FILE *fp = fopen(filename, "w");

    if (fp == NULL) //checing the file opened succesfully
    {
        printf("Error: Could not open file for writing.\n");
        return;
    }

    fprintf(fp, "%d\n", count); // total number of cars into file

    for (int i = 0; i < count; i++) //save each car's info
    {
        fprintf(fp, "%d %s %s %d %.2f %d %d %d %d %.2f %d\n",
            cars[i].id,
            cars[i].brand,
            cars[i].model,
            cars[i].year,
            cars[i].price,
            cars[i].mileage,
            cars[i].fuel,
            cars[i].transmission,
            cars[i].condition,
            cars[i].engine.capacity,
            cars[i].engine.horsepower);
    }

    fclose(fp);
    printf("Cars saved successfully.\n");
}

void loadCars(Car **cars, int *count, const char *filename)
{
    FILE *fp = fopen(filename, "r"); //total stored cars

    if (fp == NULL)
    {
        *cars = NULL;
        *count = 0;
        return;
    }

    int total;

    if (fscanf(fp, "%d", &total) != 1 || total < 0)
    {
        fclose(fp);
        *cars = NULL;
        *count = 0;
        return;
    }

    *cars = malloc(total * sizeof(Car)); //allocating memory dynmc.ly for all cars

    if (*cars == NULL && total > 0)
    {
        fclose(fp);
        *count = 0;
        return;
    }

    *count = 0;

    for (int i = 0; i < total; i++) //read car info
    {
        int result = fscanf(fp, "%d %29s %29s %d %lf %d %d %d %d %lf %d",
            &(*cars)[i].id,
            (*cars)[i].brand,
            (*cars)[i].model,
            &(*cars)[i].year,
            &(*cars)[i].price,
            &(*cars)[i].mileage,
            (int *)&(*cars)[i].fuel,
            (int *)&(*cars)[i].transmission,
            (int *)&(*cars)[i].condition,
            &(*cars)[i].engine.capacity,
            &(*cars)[i].engine.horsepower);

        if (result != 11)
            break;

        (*count)++;
    }

    fclose(fp);
}

#ifndef CAR_H
#define CAR_H

typedef struct {
    char city[30];
    char country[30];
} Location;

typedef enum {
    PETROL,
    DIESEL,
    HYBRID,
    ELECTRIC
} FuelType;

typedef enum {
    MANUAL,
    AUTOMATIC
} Transmission;

typedef struct {
    int id;
    char brand[30];
    char model[30];
    int year;
    double price;
    int mileage;
    char color[20];
    FuelType fuel;
    Transmission transmission;
    Location location;
} Car;

#endif
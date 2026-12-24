
#ifndef CAR_H
#define CAR_H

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

typedef enum {
    NEW,
    USED
} CarCondition;

typedef struct {
    double capacity;
    int horsepower;
} Engine;

typedef struct {
    int id;
    char brand[30];
    char model[30];
    int year;
    double price;
    int mileage;
    FuelType fuel;
    Transmission transmission;
    CarCondition condition;
    Engine engine;
} Car;

void displayCar(const Car *car);
void inputCar(Car *car);

#endif

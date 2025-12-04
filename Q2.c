#include <stdio.h>
#include <stdbool.h>

#define MAX_PLANETS 100

bool gravAssist[MAX_PLANETS + 1];

int totalFuelUsed = 0;
int totalGravGain = 0;
int totalSolarGain = 0;

bool hasGravAssist(int planet) {
    return gravAssist[planet];
}

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus,
                  int planet, int totalPlanets) {

    if (fuel < 0) fuel = 0;

    if (fuel <= 0) {
        printf("Planet %d: Fuel Remaining = 0 (exhausted)\n", planet);
        return 0;
    }

    if (planet > totalPlanets) {
        printf("Journey completed with fuel remaining = %d\n", fuel);
        return 1;
    }

    fuel -= consumption;
    totalFuelUsed += consumption;
    if (fuel < 0) fuel = 0;

    if (hasGravAssist(planet)) {
        fuel += recharge;
        totalGravGain += recharge;
        printf("Planet %d: Gravitational assist! +%d fuel\n", planet, recharge);
    }

    if (planet % 4 == 0) {
        fuel += solarBonus;
        totalSolarGain += solarBonus;
        printf("Planet %d: Solar recharge! +%d fuel\n", planet, solarBonus);
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    if (fuel <= 0) {
        printf("Fuel exhausted at planet %d. Mission failed.\n", planet);
        return 0;
    }

    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main(void) {
    int initialFuel, consumption, recharge, solarBonus, totalPlanets;
    int numAssistPlanets;

    printf("Enter starting fuel: ");
    scanf("%d", &initialFuel);

    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);

    printf("Enter recharge amount on gravitational assists: ");
    scanf("%d", &recharge);

    printf("Enter solar bonus (every 4th planet): ");
    scanf("%d", &solarBonus);

    printf("Enter total number of planets to visit: ");
    scanf("%d", &totalPlanets);

    printf("\nHow many planets have gravitational assist? ");
    scanf("%d", &numAssistPlanets);

    for (int i = 0; i <= MAX_PLANETS; i++)
        gravAssist[i] = false;

    printf("Enter the planet numbers (e.g., 2 5 7):\n");
    for (int i = 0; i < numAssistPlanets; i++) {
        int p;
        scanf("%d", &p);
        if (p >= 1 && p <= totalPlanets)
            gravAssist[p] = true;
    }

    printf("\n----- Mission Parameters -----\n");
    printf("Starting fuel: %d\nConsumption: %d\nGrav Assist Recharge: %d\nSolar Bonus: %d\nTotal Planets: %d\n",
           initialFuel, consumption, recharge, solarBonus, totalPlanets);

    printf("Gravitational Assist Planets: ");
    for (int i = 1; i <= totalPlanets; i++) {
        if (gravAssist[i]) printf("%d ", i);
    }
    printf("\n------------------------------\n\n");

    int success = calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets);

    printf("\n=========== FINAL MISSION SUMMARY ===========\n");
    printf("Initial Fuel: %d\n", initialFuel);
    printf("Total Fuel Consumed: %d\n", totalFuelUsed);
    printf("Fuel Gained from Gravitational Assists: %d\n", totalGravGain);
    printf("Fuel Gained from Solar Recharge: %d\n", totalSolarGain);
    int finalFuel = initialFuel - totalFuelUsed + totalGravGain + totalSolarGain;
    if (finalFuel < 0) finalFuel = 0;
    printf("Final Estimated Fuel: %d\n", finalFuel);

    if (success)
        printf("Mission Status: SUCCESS \n");
    else
        printf("Mission Status: FAILED \n");

    printf("=============================================\n");

    return 0;
}


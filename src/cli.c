#include <stdio.h>
#include <string.h>
#include "cli.h"
#include "products.h"
#include "customers.h"
#include "warehouses.h"
#include "algorithms.h"
#include "return_classification.h"
#include "resale_prediction.h" 

void displayMenu() {
    printf("=======================================\n");
    printf(" Reverse Logistics CLI Interface\n");
    printf("=======================================\n");
    printf("1. List Products\n");
    printf("2. List Customers\n");
    printf("3. List Warehouses\n");
    printf("4. Find Best Warehouse (Dijkstra's Algorithm)\n");
    printf("5. Classify Return\n");
    printf("6. Predict Resale Price (K-means Clustering)\n");
    printf("7. Exit\n");
}

/* Reads one line of input. Returns 0 if input has ended (EOF). */
static int readLine(char *buf, size_t size)
{
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Prompts until a valid integer is entered. Returns 0 on EOF. */
static int readInt(const char *prompt, int *out)
{
    char line[64];
    char extra;
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) return 0;
        if (sscanf(line, " %d %c", out, &extra) == 1) return 1;
        printf("Please enter a whole number.\n");
    }
}

/* Prompts until a valid number is entered. Returns 0 on EOF. */
static int readFloat(const char *prompt, float *out)
{
    char line[64];
    char extra;
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) return 0;
        if (sscanf(line, " %f %c", out, &extra) == 1) return 1;
        printf("Please enter a number.\n");
    }
}

void processResalePredictionKMeans()
{
    float originalPrice;
    float conditionScore;

    if (!readFloat("Enter the product's original price: ", &originalPrice)) return;
    if (originalPrice < 0) {
        printf("Price cannot be negative.\n");
        return;
    }

    if (!readFloat("Enter the product's condition score (0.0 to 1.0): ", &conditionScore)) return;
    if (conditionScore < 0.0f || conditionScore > 1.0f) {
        printf("Condition score must be between 0.0 and 1.0.\n");
        return;
    }

    float resalePrice = predictResalePriceKMeans(originalPrice, conditionScore);
    printf("Predicted Resale Price using K-means Clustering: ₹%.2f\n", resalePrice);
}

void processMenu(Product products[], int productCount, Customer customers[], int customerCount, Warehouse warehouses[], int warehouseCount) 
{
    int choice;
    do {
        displayMenu();
        if (!readInt("Enter your choice: ", &choice)) {
            printf("\nExiting...\n");
            break;
        }

        switch(choice) {
            case 1:
                listProducts(products, productCount);
                break;
            case 2:
                listCustomers(customers, customerCount);
                break;
            case 3:
                listWarehouses(warehouses, warehouseCount);
                break;

            case 4: {
                int customerId;
                if (!readInt("Enter Customer ID: ", &customerId)) break;

                int found = 0;
                double lat = 0.0, lon = 0.0;
                for (int i = 0; i < customerCount; i++) {
                    if (customers[i].id == customerId) {
                        lat = customers[i].latitude;
                        lon = customers[i].longitude;
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("Customer with ID %d not found.\n", customerId);
                    break;
                }

                int bestIndex = dijkstraFindBestWarehouse(warehouses, warehouseCount, lat, lon);
                if (bestIndex != -1) {
                    printf("Best Warehouse using Dijkstra's Algorithm:\n");
                    printf("ID: %d | Name: %s | Location: %s\n",
                           warehouses[bestIndex].id,
                           warehouses[bestIndex].name,
                           warehouses[bestIndex].location);
                } else {
                    printf("No suitable warehouse found.\n");
                }
                break;
            }

            case 5:
                processReturnClassification();
                break;
            case 6:
                processResalePredictionKMeans();
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    } while (choice != 7);
}
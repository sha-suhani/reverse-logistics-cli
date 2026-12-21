#include <stdio.h>
#include <string.h>
#include "return_classification.h"

const char* classifyReturn(const char* returnReason, const char* condition) 
{
    if (strcmp(returnReason, "Defective") == 0) {
        if (strcmp(condition, "Damaged") == 0) {
            return "Refurbish";
        } else if (strcmp(condition, "Broken") == 0) {
            return "Recycle";
        } else {
            return "Refurbish";  
        }
    } else if (strcmp(returnReason, "Minor Issue") == 0) {
        return "Resell at Discount";
    } else if (strcmp(returnReason, "Customer Remorse") == 0) {
        return "Resell at Original Price";
    } else {
        return "Manual Inspection Required";
    }
}

void processReturnClassification() 
{
    char returnReason[50] = "";
    char condition[50] = ""; 
    printf("Enter return reason (e.g., Defective, Minor Issue, Customer Remorse): ");
    if (fgets(returnReason, sizeof(returnReason), stdin) == NULL) return;
    returnReason[strcspn(returnReason, "\n")] = '\0'; 

    if (strcmp(returnReason, "Defective") == 0) {
        printf("Enter product condition (e.g., Damaged, Broken): ");
        if (fgets(condition, sizeof(condition), stdin) == NULL) return;
        condition[strcspn(condition, "\n")] = '\0';
    }

    const char* recommendation = classifyReturn(returnReason, condition);
    printf("Recommended Action: %s\n", recommendation);
}
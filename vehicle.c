#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "vehicle_db.txt"
#define USER_FILE "users_db.txt"

typedef struct {
    char vehicleNo[20], ownerName[50], mobileNo[15];
    char type[20], model[30], fuelType[20];
    char licenseNo[25], licIssue[12], licExpiry[12];
    char lastService[12], serviceCentre[50];
} Vehicle;

typedef struct {
    char username[30], password[20], role[10]; 
} User;

/* Function declarations */
void menu();
void addVehicle();
void viewVehicles();
void searchVehicle();
void editVehicle();
void deleteVehicle();
int loginSystem();
void registerUser();

User loggedInUser; 

int main() {
    if (!loginSystem()) {
        printf("\nExiting program...\n");
        return 0;
    }

    int choice;
    do {
        menu();
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            continue;
        }

        switch(choice) {
            case 1: 
                if(strcmp(loggedInUser.role, "user") == 0) addVehicle(); 
                else printf("\n[ACCESS DENIED] Only registered Users can add their own vehicle.\n"); 
                break;
            case 2: 
                if(strcmp(loggedInUser.role, "admin") == 0) viewVehicles(); 
                else printf("\n[ACCESS DENIED] Only Admins can view the full list.\n"); 
                break;
            case 3: searchVehicle(); break; 
            case 4: editVehicle(); break;   
            case 5: 
                if(strcmp(loggedInUser.role, "admin") == 0) deleteVehicle(); 
                else printf("\n[ACCESS DENIED] Only Admins can delete records.\n"); 
                break;
            case 6: printf("\nLogging out...\n"); exit(0);
            default: printf("\nInvalid option!\n");
        }
    } while(choice != 6);
    return 0;
}

/* ---------------- LOGIN & REGISTRATION ---------------- */
int loginSystem() {
    int choice;
    char uName[30], uPass[20];
    User temp;
    FILE *fp;

    printf("============================================\n");
    printf("     AUTHENTICATION: LOGIN / REGISTER\n");
    printf("============================================\n");
    printf("1. Login\n2. Register New Account (Use Veh No as ID for Users)\nChoice: ");
    scanf("%d", &choice);

    if (choice == 2) {
        registerUser();
        return loginSystem(); 
    }

    printf("\nUsername/ID: "); scanf("%s", uName);
    printf("Password   : "); scanf("%s", uPass);

    fp = fopen(USER_FILE, "r");
    if (fp == NULL) {
        printf("\nNo user database found. Please register first.\n");
        registerUser();
        return loginSystem();
    }

    while (fscanf(fp, "%s %s %s", temp.username, temp.password, temp.role) != EOF) {
        if (strcmp(uName, temp.username) == 0 && strcmp(uPass, temp.password) == 0) {
            loggedInUser = temp;
            fclose(fp);
            printf("\nLogin Successful! Welcome, %s.\n", loggedInUser.username);
            return 1;
        }
    }
    fclose(fp);
    printf("\nInvalid Username or Password!\n");
    return 0;
}

void registerUser() {
    User newUser;
    FILE *fp = fopen(USER_FILE, "a");
    printf("\n--- Create New Account ---\n");
    printf("Username (Users should use their Vehicle No): "); scanf("%s", newUser.username);
    printf("Password: "); scanf("%s", newUser.password);
    printf("Role (admin/user): "); scanf("%s", newUser.role);
    
    fprintf(fp, "%s %s %s\n", newUser.username, newUser.password, newUser.role);
    fclose(fp);
    printf("\nRegistration Successful!\n");
}

/* ---------------- MENU & VEHICLE FUNCTIONS ---------------- */
void menu() {
    printf("\n============================================\n");
    printf("    VEHICLE SERVICE & MANAGEMENT SYSTEM\n");
    printf("    Logged in as: %s [%s]\n", loggedInUser.username, loggedInUser.role);
    printf("============================================\n");
    printf("1. Add Vehicle (User Only)\n");
    printf("2. View All Vehicles (Admin Only)\n");
    printf("3. Search Vehicle (Everyone)\n");
    printf("4. Edit Vehicle (User: Own Only | Admin: All)\n");
    printf("5. Delete Vehicle (Admin Only)\n");
    printf("6. Logout\n");
    printf("--------------------------------------------\n");
}

void addVehicle() {
    Vehicle v;
    FILE *fp = fopen(FILE_NAME, "a");
    if(fp == NULL) return;
    printf("\n--- Add Details ---\n");
    printf("Owner Name: "); scanf(" %[^\n]", v.ownerName);
    printf("Mobile: "); scanf(" %s", v.mobileNo);
    printf("Vehicle No: "); scanf(" %[^\n]", v.vehicleNo);
    printf("Type/Model/Fuel: "); scanf(" %s %s %s", v.type, v.model, v.fuelType);
    printf("License No/Issue/Expiry: "); scanf(" %s %s %s", v.licenseNo, v.licIssue, v.licExpiry);
    printf("Service Date/Centre: "); scanf(" %s %[^\n]", v.lastService, v.serviceCentre);

    fprintf(fp, "%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s\n",
            v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
            v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre);
    fclose(fp);
    printf("\nVehicle added successfully!\n");
}

void viewVehicles() {
    Vehicle v;
    FILE *fp = fopen(FILE_NAME, "r");
    if(fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }
    printf("\n--- ALL VEHICLE RECORDS (Excl. License Dates) ---");
    while(fscanf(fp, " %[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                 v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
                 v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre) != EOF) {
        printf("\nVeh No: %-12s | Owner: %-15s | Mob: %-12s", v.vehicleNo, v.ownerName, v.mobileNo);
        printf("\nType: %-10s | Model: %-10s | Fuel: %-8s | Lic: %-15s", v.type, v.model, v.fuelType, v.licenseNo);
        printf("\nLast Service: %-10s | Centre: %-20s", v.lastService, v.serviceCentre);
        printf("\n---------------------------------------------------------------------------------");
    }
    fclose(fp);
}

void searchVehicle() {
    Vehicle v;
    char searchNo[20];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r");
    if(fp == NULL) return;
    printf("\nEnter Vehicle Number: "); scanf(" %[^\n]", searchNo);
    while(fscanf(fp, " %[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                 v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
                 v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre) != EOF) {
        if(strcmp(v.vehicleNo, searchNo) == 0) {
            printf("\n--- COMPLETE VEHICLE DETAILS ---");
            printf("\nVehicle Number  : %s", v.vehicleNo);
            printf("\nOwner Name      : %s", v.ownerName);
            printf("\nMobile Number   : %s", v.mobileNo);
            printf("\nVehicle Type    : %s", v.type);
            printf("\nVehicle Model   : %s", v.model);
            printf("\nFuel Type       : %s", v.fuelType);
            printf("\nLicense Number  : %s", v.licenseNo);
            printf("\nLicense Issue   : %s", v.licIssue);
            printf("\nLicense Expiry  : %s", v.licExpiry);
            printf("\nLast Service    : %s", v.lastService);
            printf("\nService Centre  : %s\n", v.serviceCentre);
            found = 1; break;
        }
    }
    if(!found) printf("\nNot Found.\n");
    fclose(fp);
}

void editVehicle() {
    Vehicle v;
    char searchNo[20];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("\nEnter Vehicle Number to Edit: ");
    scanf(" %[^\n]", searchNo);

    if(strcmp(loggedInUser.role, "user") == 0 && strcmp(loggedInUser.username, searchNo) != 0) {
        printf("\n[ACCESS DENIED] You can only edit your own vehicle (%s).\n", loggedInUser.username);
        fclose(fp); fclose(temp); remove("temp.txt");
        return;
    }

    while(fscanf(fp, " %[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                 v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
                 v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre) != EOF) {
        if(strcmp(v.vehicleNo, searchNo) == 0) {
            found = 1;
            printf("\n--- Editing All Details for %s ---\n", v.vehicleNo);
            printf("New Owner Name: "); scanf(" %[^\n]", v.ownerName);
            printf("New Mobile No: "); scanf(" %s", v.mobileNo);
            printf("New Type: "); scanf(" %s", v.type);
            printf("New Model: "); scanf(" %s", v.model);
            printf("New Fuel Type: "); scanf(" %s", v.fuelType);
            printf("New License No: "); scanf(" %s", v.licenseNo);
            printf("New Lic Issue: "); scanf(" %s", v.licIssue);
            printf("New Lic Expiry: "); scanf(" %s", v.licExpiry);
            printf("New Last Service: "); scanf(" %s", v.lastService);
            printf("New Service Centre: "); scanf(" %[^\n]", v.serviceCentre);
        }
        fprintf(temp, "%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s\n",
                v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
                v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre);
    }
    fclose(fp); fclose(temp);
    remove(FILE_NAME); rename("temp.txt", FILE_NAME);
    if(found) printf("\nAll details updated successfully!\n");
    else printf("\nRecord not found.\n");
}

void deleteVehicle() {
    Vehicle v;
    char searchNo[20];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    printf("\nEnter Vehicle Number to Delete: "); scanf(" %[^\n]", searchNo);
    while(fscanf(fp, " %[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
                 v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType,
                 v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre) != EOF) {
        if(strcmp(v.vehicleNo, searchNo) != 0)
            fprintf(temp, "%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s\n", v.vehicleNo, v.ownerName, v.mobileNo, v.type, v.model, v.fuelType, v.licenseNo, v.licIssue, v.licExpiry, v.lastService, v.serviceCentre);
        else found = 1;
    }
    fclose(fp); fclose(temp);
    remove(FILE_NAME); rename("temp.txt", FILE_NAME);
    if(found) printf("\nDeleted.\n");
}

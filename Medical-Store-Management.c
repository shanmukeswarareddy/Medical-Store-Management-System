// Simple-Medical-Store-Management-System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Structures
struct Customer { int id; char name[50]; int age; char contact[20]; };
struct Medicine { int id; char name[50]; int stock; float price; };
// Files
#define CUSTOMER_FILE "customers.dat"
#define MEDICINE_FILE "medicines.dat"
// Function prototypes
void menu(), addCustomer(), displayCustomers(), addMedicine(), displayMedicines(), searchMedicine(), generateBill();
void updateStock(int, int);
// Main function
int main() { menu(); return 0; }
// Menu
void menu() {
    int choice;
    printf("\tSHANMUKESWARA MEDICAL STORE");
    while (1) {
        printf("\n\n1. Add Customer\n2. Display Customers\n3. Add Medicine\n4. Display Medicines\n5. Search Medicine\n6. Generate Bill\n7. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addCustomer(); break;
            case 2: displayCustomers(); break;
            case 3: addMedicine(); break;
            case 4: displayMedicines(); break;
            case 5: searchMedicine(); break;
            case 6: generateBill(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
// Add Customer
void addCustomer() {
    FILE *f = fopen(CUSTOMER_FILE, "ab");
    if (!f) return;
    struct Customer c;
    printf("ID: "); scanf("%d", &c.id);
    printf("Name: "); scanf(" %[^\n]", c.name);
    printf("Age: "); scanf("%d", &c.age);
    printf("Contact: "); scanf(" %[^\n]", c.contact);
    fwrite(&c, sizeof(c), 1, f);
    fclose(f);
    printf("Customer added!\n");
}
// Display Customers
void displayCustomers() {
    FILE *f = fopen(CUSTOMER_FILE, "rb");
    struct Customer c;
    if (!f) { printf("No customers found!\n"); return; }
    printf("\nID\tName\t\tAge\tContact\n");
    while (fread(&c, sizeof(c), 1, f)) printf("%d\t%s\t\t%d\t%s\n", c.id, c.name, c.age, c.contact);
    fclose(f);
}
// Add Medicine
void addMedicine() {
    FILE *f = fopen(MEDICINE_FILE, "ab");
    if (!f) return;
    struct Medicine m;
    printf("ID: "); scanf("%d", &m.id);
    printf("Name: "); scanf(" %[^\n]", m.name);
    printf("Stock: "); scanf("%d", &m.stock);
    printf("Price: "); scanf("%f", &m.price);
    fwrite(&m, sizeof(m), 1, f);
    fclose(f);
    printf("Medicine added!\n");
}
// Display Medicines
void displayMedicines() {
    FILE *f = fopen(MEDICINE_FILE, "rb");
    struct Medicine m;
    if (!f) { printf("No medicines found!\n"); return; }
    printf("\nID\tName\t\tStock\tPrice\n");
    while (fread(&m, sizeof(m), 1, f)) printf("%d\t%s\t\t%d\t%.2f\n", m.id, m.name, m.stock, m.price);
    fclose(f);
}
// Search Medicine
void searchMedicine() {
    FILE *f = fopen(MEDICINE_FILE, "rb");
    struct Medicine m;
    int id, found = 0;
    if (!f) { printf("No medicines found!\n"); return; }
    printf("Medicine ID: "); scanf("%d", &id);
    while (fread(&m, sizeof(m), 1, f)) {
        if (m.id == id) {
            printf("Name: %s\nStock: %d\nPrice: %.2f\n", m.name, m.stock, m.price);
            found = 1; break;
        }
    }
    if (!found) printf("Medicine not found!\n");
    fclose(f);
}
// Generate Bill
void generateBill() {
    FILE *custFile = fopen(CUSTOMER_FILE, "rb"), *medFile = fopen(MEDICINE_FILE, "rb");
    struct Customer c; struct Medicine m;
    int cust_id, med_id, qty, found_c = 0, found_m = 0;
    if (!custFile || !medFile) return;
    printf("CMR MEDICAL RECIPT \n");
    printf("Customer ID:"); scanf("%d", &cust_id);
    while (fread(&c, sizeof(c), 1, custFile)) if (c.id == cust_id) { found_c = 1; break; }
    fclose(custFile);
    if (!found_c) { printf("Customer not found!\n"); return; }
    printf("Medicine ID: "); scanf("%d", &med_id);
    printf("Quantity: "); scanf("%d", &qty);
    while (fread(&m, sizeof(m), 1, medFile)) {
        if (m.id == med_id && m.stock >= qty) {
            printf("\nCMR MEDICAL RECIPT \n\nName: %s\nMedicine: %s\nQuantity: %d\nTotal: %.2f\n", c.name, m.name, qty, m.price * qty);
            found_m = 1;
            updateStock(med_id, qty);
            break;
        }
    }
    if (!found_m) printf("Medicine not found or insufficient stock!\n");
    fclose(medFile);
}
// Update Stock
void updateStock(int id, int qty) {
    FILE *f = fopen(MEDICINE_FILE, "rb+");
    struct Medicine m;
    if (!f) return;
    while (fread(&m, sizeof(m), 1, f)) {
        if (m.id == id) {
            m.stock -= qty;
            fseek(f, -sizeof(m), SEEK_CUR);
            fwrite(&m, sizeof(m), 1, f);
            break;
        }
    }
    fclose(f);
}
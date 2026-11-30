#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include <ctime>
using namespace std;

const int MAX = 500;
const int LOW_STOCK_LIMIT = 10;
const int NEAR_EXPIRY_DAYS = 30;

// Nested Date Structure
struct Date
{
    int day, month, year;
};

// Medicine Structure
struct Medicine
{
    string name;
    string batchNumber;

    int quantity;
    float price;
    Date expiryDate;
};

// Function to convert date into number of days
long long dateValue(Date d)
{
    return (long long)d.year * 10000 +
           (long long)d.month * 100 + d.day;
}

// Function to check valid date
bool validDate(Date d)
{
    if (d.year < 1 || d.month < 1 || d.month > 12 ||
        d.day < 1 || d.day > 31)
        return false;

    int daysInMonth[] = {
        31,28,31,30,31,30,31,31,30,31,30,31
    };

    bool leap = (d.year % 400 == 0) ||
                (d.year % 4 == 0 && d.year % 100 != 0);

    if (leap)
        daysInMonth[1] = 29;

    return d.day <= daysInMonth[d.month - 1];
}

// Convert date into serial days for accurate comparison
long long serialDays(Date d)
{
    int y = d.year;
    int m = d.month;
    int day = d.day;

    y -= (m <= 2);

    long long era = y / 400;
    unsigned int yoe = y - era * 400;
    unsigned int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    unsigned int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;

    return era * 146097LL + doe;
}

// StockManager Class
class StockManager
{
private:
    Medicine stock[MAX];
    int count;

public:

    StockManager()
    {
        count = 0;
    }

    // Load records from file
    void loadFromFile()
    {
        ifstream file("stock.txt");

        if (!file)
            return;

        count = 0;

        while (count < MAX &&
               getline(file, stock[count].name, '|'))
        {
            if (!(file >> stock[count].batchNumber))
                break;

            if (!(file >> stock[count].quantity))
                break;

            if (!(file >> stock[count].price))
                break;

            char separator;

            if (!(file >> stock[count].expiryDate.day))
                break;

            file >> separator;
            file >> stock[count].expiryDate.month;
            file >> separator;
            file >> stock[count].expiryDate.year;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!validDate(stock[count].expiryDate))
                continue;

            count++;
        }

        file.close();

        cout << "\nStock records loaded successfully!";
        cout << "\nTotal Records: " << count << "\n";
    }

    // Save all records to file
    void saveToFile()
    {
        ofstream file("stock.txt");

        if (!file)
        {
            cout << "\nUnable to open file!\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            file << stock[i].name << "|"
                 << stock[i].batchNumber << " "
                 << stock[i].quantity << " "
                 << stock[i].price << " "
                 << stock[i].expiryDate.day << "/"
                 << stock[i].expiryDate.month << "/"
                 << stock[i].expiryDate.year << "\n";
        }

        file.close();

        cout << "\nStock saved successfully in stock.txt!\n";
    }

    // Add medicine
    void addMedicine()
    {
        if (count >= MAX)
        {
            cout << "\nStorage is full!\n";
            return;
        }

        Medicine m;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Medicine Name: ";
        getline(cin, m.name);

        cout << "Enter Batch Number: ";
        getline(cin, m.batchNumber);

        cout << "Enter Quantity: ";
        if (!(cin >> m.quantity) || m.quantity < 0)
        {
            cout << "Invalid quantity!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Enter Price: ";
        if (!(cin >> m.price) || m.price < 0)
        {
            cout << "Invalid price!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Enter Expiry Date (DD MM YYYY): ";
        if (!(cin >> m.expiryDate.day
                  >> m.expiryDate.month
                  >> m.expiryDate.year) ||
            !validDate(m.expiryDate))
        {
            cout << "Invalid expiry date!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        stock[count] = m;
        count++;

        // Append new medicine to existing file
        ofstream file("stock.txt", ios::app);

        if (file)
        {
            file << m.name << "|"
                 << m.batchNumber << " "
                 << m.quantity << " "
                 << m.price << " "
                 << m.expiryDate.day << "/"
                 << m.expiryDate.month << "/"
                 << m.expiryDate.year << "\n";

            file.close();
        }
        else
        {
            cout << "Warning: Could not save record to file!\n";
        }

        cout << "\nMedicine added successfully!\n";
    }

    // Display all medicines
    void displayStock()
    {
        if (count == 0)
        {
            cout << "\nNo medicine records available!\n";
            return;
        }

        cout << "\n";
        cout << left
             << setw(20) << "Medicine"
             << setw(15) << "Batch No"
             << setw(10) << "Quantity"
             << setw(12) << "Price"
             << "Expiry Date\n";

        cout << string(75, '-') << "\n";

        for (int i = 0; i < count; i++)
        {
            cout << left
                 << setw(20) << stock[i].name
                 << setw(15) << stock[i].batchNumber
                 << setw(10) << stock[i].quantity
                 << setw(12) << fixed << setprecision(2)
                 << stock[i].price;

            cout << setfill('0')
                 << setw(2) << stock[i].expiryDate.day << "/"
                 << setw(2) << stock[i].expiryDate.month << "/"
                 << stock[i].expiryDate.year
                 << setfill(' ') << "\n";
        }
    }

    // Function Overloading: Search by name
    void searchMedicine(string name)
    {
        bool found = false;

        for (int i = 0; i < count; i++)
        {
            if (stock[i].name == name)
            {
                cout << "\nMedicine Found!";
                cout << "\nName: " << stock[i].name;
                cout << "\nBatch: " << stock[i].batchNumber;
                cout << "\nQuantity: " << stock[i].quantity;
                cout << "\nPrice: " << stock[i].price << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "\nMedicine not found!\n";
    }

    // Function Overloading: Search by batch number
    void searchMedicine(int batch)
    {
        bool found = false;

        for (int i = 0; i < count; i++)
        {
            if (stock[i].batchNumber == to_string(batch))
            {
                cout << "\nMedicine Found: " << stock[i].name << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "\nMedicine not found!\n";
    }

    // Check expired medicines
    void checkExpired(Date today)
    {
        int total = 0;

        cout << "\n========== EXPIRED MEDICINES ==========\n";

        for (int i = 0; i < count; i++)
        {
            if (serialDays(stock[i].expiryDate) <
                serialDays(today))
            {
                cout << stock[i].name
                     << " | Batch: " << stock[i].batchNumber
                     << " | Expiry: "
                     << stock[i].expiryDate.day << "/"
                     << stock[i].expiryDate.month << "/"
                     << stock[i].expiryDate.year << "\n";

                total++;
            }
        }

        if (total == 0)
            cout << "No expired medicines found.\n";

        cout << "Total Expired Medicines: " << total << "\n";
    }

    // Check near expiry medicines
    void checkNearExpiry(Date today)
    {
        int total = 0;

        cout << "\n========== NEAR EXPIRY MEDICINES ==========\n";

        for (int i = 0; i < count; i++)
        {
            long long difference =
                serialDays(stock[i].expiryDate) -
                serialDays(today);

            if (difference >= 0 &&
                difference <= NEAR_EXPIRY_DAYS)
            {
                cout << stock[i].name
                     << " | Batch: " << stock[i].batchNumber
                     << " | Days Left: " << difference << "\n";

                total++;
            }
        }

        if (total == 0)
            cout << "No near-expiry medicines found.\n";

        cout << "Total Near-Expiry Medicines: " << total << "\n";
    }

    // Check low stock
    void checkLowStock()
    {
        int total = 0;

        cout << "\n========== LOW STOCK ALERT ==========\n";

        for (int i = 0; i < count; i++)
        {
            if (stock[i].quantity <= LOW_STOCK_LIMIT)
            {
                cout << stock[i].name
                     << " | Quantity: "
                     << stock[i].quantity << "\n";

                total++;
            }
        }

        if (total == 0)
            cout << "No low stock medicines found.\n";

        cout << "Total Low Stock Items: " << total << "\n";
    }

    // Append a medicine batch directly
    void appendBatch()
    {
        addMedicine();
    }

    // Get current date from user
    Date getToday()
    {
        Date today;

        while (true)
        {
            cout << "\nEnter Today's Date (DD MM YYYY): ";

            if (cin >> today.day >> today.month >> today.year
                && validDate(today))
                break;

            cout << "Invalid date! Please enter again.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        return today;
    }
};

// Main Function
int main()
{
    StockManager manager;

    manager.loadFromFile();

    int choice;

    do
    {
        cout << "\n\n==========================================";
        cout << "\n   PHARMACY EXPIRY & STOCK ALERT TRACKER";
        cout << "\n==========================================";

        cout << "\n1. Add New Medicine";
        cout << "\n2. Display All Medicines";
        cout << "\n3. Search Medicine By Name";
        cout << "\n4. Check Expired Medicines";
        cout << "\n5. Check Near-Expiry Medicines";
        cout << "\n6. Check Low Stock";
        cout << "\n7. Save Stock To File";
        cout << "\n8. Exit";

        cout << "\n==========================================";
        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice))
        {
            cout << "\nPlease enter a valid number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                manager.addMedicine();
                break;

            case 2:
                manager.displayStock();
                break;

            case 3:
            {
                string name;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\nEnter Medicine Name: ";
                getline(cin, name);

                manager.searchMedicine(name);
                break;
            }

            case 4:
            {
                Date today = manager.getToday();
                manager.checkExpired(today);
                break;
            }

            case 5:
            {
                Date today = manager.getToday();
                manager.checkNearExpiry(today);
                break;
            }

            case 6:
                manager.checkLowStock();
                break;

            case 7:
                manager.saveToFile();
                break;

            case 8:
                manager.saveToFile();
                cout << "\nThank you for using Pharmacy Tracker!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 8);

    return 0;
}
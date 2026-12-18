// =============================================
// SUPERMARKET MANAGEMENT SYSTEM (CS101)
// =============================================
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>        // for setw() - neat columns
using namespace std;

const int MAX = 100; // maximum number of products


// One product in the store
struct Product {
 int id;
 string name;
 string category;
 double price;
 int quantity;
};



//---------- Show all products----------
void showProducts(Product list[],int count){
//setw(n) gives each column a fix width of n spaces
cout<<endl<<left;
cout<< setw(6) << "ID" << setw(16) << "Name" << setw(16 )<< "Category"
<< setw(10) << "Price" << "Qty" <<endl;
cout<<"--------------------------------------------------\n";
for(int i=0 ; i<count ; i++){
    cout<<setw(6)<<list[i].id
         <<setw(16)<<list[i].name
         <<setw(16)<<list[i].category
         <<setw(10)<<list[i].price
         <<list[i].quantity<<endl;
}
}

// ---------- Safe input: keeps asking until a NUMBER is typed ----------
int getNumber() {
 int x;
 while (!(cin >> x)) { // true when user typed letters
 cin.clear(); // fix cin
 cin.ignore(1000, '\n'); // delete the wrong input
 cout << "Please enter a number: ";
 }
 return x;
}
// same thing, but for prices (decimal numbers)
double getDecimal() {
 double x;
 while (!(cin >> x)) {
 cin.clear();
 cin.ignore(1000, '\n');
 cout << "Please enter a number: ";
 }
 return x;
}


// ---------- Find a product by its ID ----------
// returns the position in the array, or -1 if not found
int findProduct(Product list[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return i;
        }
    }
    return -1;
}



// ---------- Save all products to a file ----------
void saveProducts(Product list[], int count) {
 ofstream file("products.txt");
 file << count << endl;
 for (int i = 0; i < count; i++) {
 file << list[i].id << endl;
 file << list[i].name << endl;
 file << list[i].category << endl;
 file << list[i].price << endl;
 file << list[i].quantity << endl;
 }
 file.close();
}




//---------- Add a new product ----------
void addProduct(Product list[], int &count) {
     if (count == MAX) {
        cout << "Store is full!\n";
        return;
 }

 Product p;
cout << "Enter ID: ";
 p.id = getNumber();

  if (findProduct(list, count, p.id) != -1) {
      cout << "This ID already exists!\n";
      return;
 }

          
 cin.ignore();
 cout << "Enter name: ";
 getline(cin, p.name);
 cout << "Enter category: ";
 getline(cin, p.category);
 cout << "Enter price: ";
 p.price = getDecimal();
 cout << "Enter quantity: ";
 p.quantity = getNumber();

  list[count] = p;
 count++;
 cout << "Product added!\n";
  }



  // ---------- Search by name ---------
void searchProduct(Product list[], int count) {
    string name;
     cout << "Enter product name: ";  
     cin.ignore();  
     getline(cin, name);

    for (int i = 0; i < count; i++) {
     if (list[i].name == name) {
     cout << "Found: ID " << list[i].id << ", Price " << list[i].price
    << ", Stock " << list[i].quantity << endl;
     return;
     }  
     }   
     cout << "Product not found!\n";
     }



     // ---------- Load products from the file ----------
void loadProducts(Product list[], int &count) {
    ifstream file("products.txt");

    if (!file) { // file not found -> first time running
        list[0] = {1, "Milk", "Dairy", 280, 40};
        list[1] = {2, "Bread", "Bakery", 150, 25};
        list[2] = {3, "Eggs", "Dairy", 420, 30};
        list[3] = {4, "Rice", "Grocery", 350, 50};
        list[4] = {5, "Shampoo", "Personal Care", 650, 4};
        count = 5;
        return;
 }

 file >> count;
 for (int i = 0; i < count; i++) {
     file >> list[i].id;
     file.ignore(); // skip the leftover newline
     getline(file, list[i].name);
     getline(file, list[i].category);
     file >> list[i].price;
    file >> list[i].quantity;
 }
 file.close();
}

// ---------- Update price or stock (uses a POINTER) ----------
void updateProduct(Product list[], int count) {
     int id;
     cout << "Enter product ID: ";
    id = getNumber();

     int index = findProduct(list, count, id);
      if (index == -1) {
         cout << "Product not found!\n";
          return;
      }

 Product *p = &list[index];   // p points to that product

 int choice;
cout << "1. Change price\n2. Add stock\nChoice: ";
 choice = getNumber();

  if (choice == 1) {
 cout << "New price: ";
   p->price = getDecimal();
    } else if (choice == 2) {
      int extra;
     cout << "How many to add: ";
    extra = getNumber();
    p->quantity = p->quantity + extra;
     } else {
         cout << "Invalid choice!\n";
           return;
     }
       cout << "Product updated!\n";
    }


   // ---------- Low stock report ----------
void lowStock(Product list[], int count) {
 cout << "\nProducts with less than 10 in stock:\n";
 bool found = false;
 for (int i = 0; i < count; i++) {
 if (list[i].quantity < 10) {
 cout << list[i].name << " - only " << list[i].quantity << " left\n";
 found = true;
 }
 }
 if (found == false) {
 cout << "All products are well stocked.\n";
 }
} 


// ---------- Make a bill ----------
void makeBill(Product list[], int count) {
    int cartIndex[50]; // which product
    int cartQty[50]; // how many
    int items = 0;

    while (items < 50) {
       int id;
       cout << "\nEnter product ID (0 to finish): ";
       id = getNumber();
       if (id == 0) {
           break;
    }
    int index = findProduct(list, count, id);
    if (index == -1) {
       cout << "Product not found!\n";
       continue;
    }
    int qty;
    cout << "Quantity: ";
    qty = getNumber();
    if (qty <= 0 || qty > list[index].quantity) {
       cout << "Not possible! Stock available: " << list[index].quantity << endl;
       continue;
    }
    list[index].quantity = list[index].quantity - qty; // reduce stock
    cartIndex[items] = index;
    cartQty[items] = qty;
    items++;
    cout << "Added to bill.\n";
    }
    if (items == 0) {
       cout << "No items. Bill cancelled.\n";
       return;
    }
 // ----- print receipt -----
    double subtotal = 0;
    cout << "\n=========== RECEIPT ===========\n";
    for (int i = 0; i < items; i++) {
         int index = cartIndex[i];
         double lineTotal = list[index].price * cartQty[i];
         cout << list[index].name << " x" << cartQty[i] << " = Rs " << lineTotal << endl;
         subtotal = subtotal + lineTotal;
    }
    double discount = 0;
    if (subtotal >= 5000) {
    discount = subtotal * 0.05; // 5% off on 5000 or more
    }
 double tax = (subtotal - discount) * 0.17; // 17% GST
 double total = subtotal - discount + tax;
 cout << "-------------------------------\n";
 cout << "Subtotal : Rs " << subtotal << endl;
 cout << "Discount : Rs " << discount << endl;
 cout << "GST 17% : Rs " << tax << endl;
 cout << "TOTAL : Rs " << total << endl;
 cout << "===============================\n";
 double paid;
 cout << "Amount paid: Rs ";
 paid = getDecimal();
 while (paid < total) {
       cout << "Not enough money! Enter again: Rs ";
       paid = getDecimal();
 }
 cout << "Change: Rs " << paid - total << endl;
 cout << "Thank you for shopping!\n";
 // save this sale in the sales file (ios::app = add to the end)
 ofstream file("sales.txt", ios::app);
 file << "Bill with " << items << " items, Total = Rs " << total << endl;
 file.close();
}

// ---------- Delete a product ----------
void deleteProduct(Product list[], int &count) {
 int id;
  cout << "Enter product ID to delete: ";
   id = getNumber();

 int index = findProduct(list, count, id);
    if (index == -1) {
        cout << "Product not found!\n";
     return;
    }

// move every product after it one step back
 for (int i = index; i < count - 1; i++) {
    list[i] = list[i + 1];
 }
   count--;
   cout << "Product deleted!\n";
}

// ---------- Sort by price (bubble sort) ----------
void sortByPrice(Product list[], int count) {
 for (int i = 0; i < count - 1; i++) {
 for (int j = 0; j < count - 1 - i; j++) {
 if (list[j].price > list[j + 1].price) {
 Product temp = list[j];
 list[j] = list[j + 1];
 list[j + 1] = temp;
 }
 }
 }
 cout << "Sorted from cheapest to most expensive:";
 showProducts(list, count);
}

// ---------- Show all past sales ----------
void showSales() {
 ifstream file("sales.txt");
 if (!file) {
 cout << "No sales yet.\n";
 return;
 }
 string line;
 cout << "\n--- Sales History ---\n";
 while (getline(file, line)) {
 cout << line << endl;
 }
 file.close();
}



// ---------- Admin menu ----------
void adminMenu(Product list[], int &count) {
    int choice;
    do {
        cout << "\n----- ADMIN MENU -----\n";
        cout << "1. Show products\n";
        cout << "2. Add product\n";
        cout << "3. Update product\n";
        cout << "4. Delete product\n";
        cout << "5. Search product\n";
        cout << "6. Low stock report\n";
        cout << "7. Sort by price\n";
        cout << "8. Sales history\n";
        cout << "0. Logout\n";
        cout << "Choice: ";
        choice = getNumber();

        switch (choice) {
            case 1: showProducts(list, count); break;
            case 2: addProduct(list, count); break;
            case 3: updateProduct(list, count); break;
            case 4: deleteProduct(list, count); break;
            case 5: searchProduct(list, count); break;
            case 6: lowStock(list, count); break;
            case 7: sortByPrice(list, count); break;
            case 8: showSales(); break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
        saveProducts(list, count); // save after every action
    }    while (choice != 0);
}

// ---------- Cashier menu ----------
void cashierMenu(Product list[], int &count) {
 int choice;
 do {
 cout << "\n----- CASHIER MENU -----\n";
 cout << "1. Show products\n";
 cout << "2. Make a bill\n";
 cout << "0. Back\n";
 cout << "Choice: ";
 choice = getNumber();
 switch (choice) {
 case 1: showProducts(list, count); break;
 case 2: makeBill(list, count); break;
 case 0: break;
 default: cout << "Invalid choice!\n";
 }
 saveProducts(list, count);
 } while (choice != 0);
}




// =============================================
int main() {
    Product products[MAX];
    int count = 0;
    loadProducts(products, count);
    int choice;
    do {
       cout << "\n==============================\n";
       cout << " SUPERMARKET MANAGEMENT SYSTEM\n";
       cout << "==============================\n";
       cout << "1. Admin\n";
       cout << "2. Cashier\n";
       cout << "0. Exit\n";
       cout << "Choice: ";
       choice = getNumber();

       if (choice == 1) {
           string password;
           cout << "Enter password: ";
           cin >> password;
           if (password == "admin123") {
               adminMenu(products, count);
            } else {
                cout << "Wrong password!\n";
            }
        } else if (choice == 2) {
            cashierMenu(products, count);
        } else if (choice != 0) {
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
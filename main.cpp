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
void showproducts(Product list[],int count){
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

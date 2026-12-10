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
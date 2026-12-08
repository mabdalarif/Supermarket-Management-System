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

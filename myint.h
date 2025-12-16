// starter file for MyInt class header
/*Sienna Veidis
COP 3330 sec 5
Assignment 5
Header file for the MyInt type, storing numbers in an array to create ints that can surpass the capacity of a regular int or long */
#include <iostream>
using namespace std;
class MyInt
{
   // these overload starters are declared as friend functions

   friend MyInt operator+ (const MyInt& x, const MyInt& y);
   // add in multiplication, as well

   friend bool operator< (const MyInt& x, const MyInt& y);
   friend bool operator> (const MyInt& x, const MyInt& y);
   // add in the other comparison overloads, as well

   // declare overloads for input and output (MUST be non-member functions)
   //  you may make them friends of the class
   friend bool operator== (const MyInt& x, const MyInt& y);
   friend bool operator!= (const MyInt& x, const MyInt& y);
   friend bool operator<= (const MyInt& x, const MyInt& y);
   friend bool operator>= (const MyInt& x, const MyInt& y);
   friend MyInt operator+ (const MyInt& x, const MyInt& y);
   friend MyInt operator* (const MyInt& x, const MyInt& y);
   friend istream& operator>>(istream& i,  MyInt& x);
   friend ostream& operator<<(ostream& i,  const MyInt& x);
   friend MyInt operator++ ( MyInt& x);
   friend MyInt operator++ ( MyInt& x, int);
   friend MyInt operator-- ( MyInt& x);
   friend MyInt operator-- ( MyInt& x, int);
   


public:
   MyInt(int n = 0);		// first constructor
   MyInt(const char *number);
   MyInt(const MyInt &x);
   MyInt& operator= (const MyInt& x);
   ~MyInt();

   int getIntSize (int n);

   // be sure to add in the second constructor, and the user-defined 
   //  versions of destructor, copy constructor, and assignment operator

private:
int arraySize,currentSize;
int *myInt = nullptr;
void resize(int n);

   // member data (suggested:  use a dynamic array to store the digits)

};
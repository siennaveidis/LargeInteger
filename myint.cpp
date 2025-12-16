/*Sienna Veidis
COP 3330 sec 5
Assignment 5
Definition file for the MyInt type, storing numbers in an array to create ints that can surpass the capacity of a regular int or long */
#include <iostream>
#include "myint.h"
#include <cctype>

using namespace std;

int C2I(char c)
// converts character into integer (returns -1 for error)
{
   if (c < '0' || c > '9')	return -1;	// error
   return (c - '0');				// success
}

char I2C(int x)
// converts single digit integer into character (returns '\0' for error)
{
   if (x < 0 || x > 9)		return '\0';	// error
   return (static_cast<char>(x) + '0'); 	// success
}

// c string constructor
 MyInt::MyInt(const char *number)
 {
    int size = 0;
    for (int i = 0; number[i] != '\0'; i++)                                 //iterate through string
    {
        if (!isdigit(number[i]))
        {
            myInt = new int[1];                                             //error checking
            myInt[0] = 0;
            currentSize = 1;
            arraySize = 1;
            return;
        }
        size++;
    }

    myInt = new int[size];
    for (int i = 0; i < size; i++)
    {
        myInt[i] = C2I(number[i]);                                          //storing accurate inputs

    }
    arraySize = size;
    currentSize = arraySize;                                                //update member data
 }
//int constructor
 MyInt::MyInt(int n)
 {
    if (n < 0)
    {
        myInt = new int[1];  
        myInt[0] = 0;
        currentSize = 1;
        arraySize = 1;
    }
    else

    {
        int size = MyInt::getIntSize(n);
        myInt = new int[size];                                                  //make array based on number of digits in int passed in
        for (int i = size - 1; i > -1; i--)
        {
            myInt[i] = n % 10;                                                  //input each digit into its own slot
            n = n/10;
        }
        arraySize = size;                                                       //update member data
        currentSize = arraySize;
    }
 }
//less than
 bool operator< (const MyInt& x, const MyInt& y)
 {
    if (x.currentSize < y.currentSize)
    return true;                                                //if the first object has less digits than the second it will always be true
    else if (x.currentSize > y.currentSize)
    return false;    
    else if (x.currentSize == y.currentSize)
    {
        for (int i = 0; i < y.currentSize; i++)
        {
            if (x.myInt[i] < y.myInt[i])
            return true;                                        //iterates through the array and whenever 2 numbers dont match the function returns outcome
            else if (x.myInt[i] > y.myInt[i])
            return false;
        }
    }

    return false;                                               //catch 
 }
//equivelant
 bool operator== (const MyInt& x, const MyInt& y) 
 {
   if (x < y == false && y < x == false)                    //if neither objects are less than the other they must be equal
   return true;
   else 
   return false;
 }
 //not equal
bool operator!= (const MyInt& x, const MyInt& y)
{
    if ((x == y) == false)                                      //returns the oppoite of the equals function
    return true;
    else
    return false;
}
bool operator<= (const MyInt& x, const MyInt& y)
{
    if (x < y || x == y)
    return true;
    else
    return false;
}

bool operator>(const MyInt& x, const MyInt& y)
{   
    if (x < y == false && y != x)                    
    return true;
    else 
    return false;
}
bool operator>= (const MyInt& x, const MyInt& y)
{
    if (x > y || y == x)                    
    return true;
    else 
    return false;
}
//helper function to find number of digits in an int
int MyInt::getIntSize (int n)
{
    int size = 1;                                               //size will always be at least 1
    int div;

    for (div = 10; n/div != 0; div*= 10)
    {
        if (n/div != 0)                                         //keeps doing integer division by multiples of 10 until it gets to 0 
        size++;                                                 //increment size each loop
    }

    return size;
}
//extraction operator 
istream& operator>>(istream& is,  MyInt& x)
{
    int index = 0;

    if (x.myInt != nullptr)
    {
        delete [] x.myInt;                              //deletes anything that may be stored
        x.myInt = nullptr;
    }

    
    x.myInt =  new int[1];

    //x.myInt[0] = 0;
    x.arraySize = 1;                                    //init array size to 0
    x.currentSize = index + 1;
     while (isspace(is.peek()))
     {
        is.get();                                      //ignore leading white space
     }

     int exit = 0;
    while (isdigit(is.peek()))                         //check if the chars are digits 
    {
        if (index < x.arraySize)
        x.myInt[index] = C2I(is.get());                  //grab char
        else
        {
            x.resize(x.currentSize + 5);                      //grow if needed
            x.myInt[index] = C2I(is.get());
        }
        ++index;
        ++x.currentSize;

    }

    
    x.currentSize = index;
    x.resize(x.currentSize);
    x.arraySize = x.currentSize;                            //resize to get rid of extra slots and update member data
    return is;

}
//helper resize fuction
void MyInt::resize(int n)

{
    int* temp = new int[n];                                 //create array of desired size
    int smaller,bigger;
    if (currentSize < n || currentSize == n)
    {
        smaller = currentSize;
        bigger = n;
    }
    else
    {
        smaller = n;
        bigger = currentSize;
    }

    for (int i = 0; i < smaller; i++)
    {
        temp[i] = myInt[i];                                 //populate
    }

    if (bigger == n)
    {
        for (int i = smaller; i < bigger; i++)
        temp[i] = 0;
    }
    delete [] myInt;
    myInt = temp;
    arraySize = n;                                          //update member data
    currentSize = n;
    
}

MyInt operator+ (const MyInt& x, const MyInt& y)
{
    int big;
    if (x.currentSize > y.currentSize)
    {
        big = x.currentSize;
    }
    else
    big = y.currentSize;

    int* result = new int[big+1];

    result[0] = 0; 
    for (int i = 1; i < big+1; i++)
    {
        if (big == y.currentSize)
        result[i] = y.myInt[i-1];
        else                                                            //populate return object with larger number values
        result[i] = x.myInt[i-1];

    }
                                                          

    int loops = 0;
    if (big == y.currentSize)
    {
        int dif = (big + 1) - x.currentSize;
        for (int i = big; i > 0 && loops < x.currentSize; i--)
        {

            result[i]+= x.myInt[i-dif];                             //add corresponding index of smaller number
            if (result[i] > 9)
            {
                result[i-1]+= 1;
                result[i] = result[i] - 10;                         //carry over
            }
            ++loops;
        }
        for (int i = big; i > -1 + 1;i--)
        {
            if (result[i] > 9)
            {
                result[i-1]+= 1;
                result[i] = result[1] - 10; 
            }
        }
        if (result[1] > 9)
        {
            result[0]+= 1;
            result[1] = result[1] - 10; 
        }
         
    }
    else
    {

        loops =0;
        int dif = (big + 1) - y.currentSize;
        for (int i = big; i > 0 && loops < y.currentSize; i --)
        {
            
            result[i]+= y.myInt[i-dif];                                //logic for opposite case
            
            if (result[i] > 9)
            {
                
                result[i-1]+= 1;
                result[i] = result[i] - 10;

                
            }
         
            ++loops;
            
        }
       for (int i = big-1; i > 0 + 1;i--)
        {
            if (result[i] > 9)
            {
                
                result[i-1]+= 1;
                result[i] = result[i] - 10; 
                
            }
        }

        if (result[1] > 9)
        {
            result[0]+= 1;
            result[1] = result[1] - 10; 
        }

    }

    MyInt n;
    n.myInt = result;                                               //create and assign myint object
    n.currentSize = big+1;
    n.arraySize = big+1;

     
    if (n.myInt[0] == 0)
    {
        
        for (int i = 0; i < big; i++)
        {
            int temp = n.myInt[i+1];
            n.myInt[i] = temp;      
        }
        n.resize(big);
        n.currentSize = big;                                            //resize and update member data if needed
        n.arraySize = big;
        
        return n;
    }

   
    return n;
    
}
//extraction operator
ostream& operator<<(ostream& o,  const MyInt& x)
{
    int size = x.currentSize;

    for (int i = 0; i < size; i++)
    {
        o <<x.myInt[i];                                    //print each index one after another
    }
    return o;
}
//copy construct
MyInt::MyInt(const MyInt &x)
{
    currentSize = x.currentSize;                        //copy member data
    arraySize = x.arraySize;

    myInt = new int[currentSize];                       //make array of same size

    for (int i = 0; i < currentSize; i++)
    {
        myInt[i] = x.myInt[i];                          //copy
    }
    
}
//assignment operator
MyInt& MyInt::operator= (const MyInt& x)
{
    if (this != &x)
    {
        delete [] myInt;                                                //delete data            
        myInt = new int[x.currentSize];                                 //make array of same size
        for (int i = 0; i < x.currentSize; i++)
        {
            myInt[i] = x.myInt[i];                                      //copy
        }
    }
    currentSize = x.currentSize;                                        //copy member data
    arraySize = x.arraySize;
    
    return *this;
    
}
MyInt operator* (const MyInt& x, const MyInt& y)
{
    int * result = new int[x.currentSize + y.currentSize];              //make array the max size it could be
    

    for (int i = 0; i < (x.currentSize + y.currentSize); i++)
    {
        result[i] = 0;                                                    //init array to zero to avoid garbage values
    }
    int count = 1;
    if (y.currentSize >= x.currentSize)
    {
        
        for (int i = x.currentSize; i > 0; i--)
        { 
            for(int j = y.currentSize; j > 0; j--)
            {
                    int temp = (y.myInt[j-1] * x.myInt[i-1]) + result[(i+j)-1];         //product
                    
                    result[(i+j)-1] = temp % 10;                                        //products mod gets stored
                    result[(i+j)-2] += temp / 10;                                       //carry over
                    
            }
            
        }
    }
    else 
    {
        
        for (int i = y.currentSize; i > 0; i--)
        {
            
            for(int j = x.currentSize; j > 0; j--)
            {
                
                    int temp = (x.myInt[j-1] * y.myInt[i-1]) + result[(i+j)-1];         //product
                    
                    
                    result[(i+j)-1] = temp % 10;                                        //products mod gets stored
                    result[(i+j)-2] += temp / 10;                                       //carry over
            }
        }
    }

    MyInt n;
    n.myInt = result;                                                                   //create and assign myint object
    n.currentSize = x.currentSize + y.currentSize;

    if (n.myInt[0] == 0)
    {
        int zeroCount = 0;
        for (int i = 0; n.myInt[i] == 0; i++)
        {
            ++zeroCount;
        }
        int sub = zeroCount;
        while (zeroCount > 0)
        {
            for (int i = 0; i < n.currentSize-1 ; i++)
            {
                int temp = n.myInt[i+1];
                n.myInt[i] = temp;
                
            }
        --zeroCount;
        }


        n.resize(n.currentSize - sub);
    }
    return n;
}
//PRE
MyInt operator++ (MyInt& x)
{
    MyInt y = 1;
    x = x + y;
    return x;                                   //increment and return
}
//POST
MyInt operator++ (MyInt& x, int)
{
    MyInt temp = x;
    MyInt y = x+1;
    x = y;
    temp.currentSize = x.currentSize;
    return temp;                                //increment and return original val
}
//pre dec
MyInt operator--( MyInt& x)
{
    if (x.myInt[x.currentSize -1] == 0)
    {
        int count = 1;
        for (int i = x.currentSize -1; x.myInt[i] == 0; i--)
        {
            x.myInt[i] = 9;
            count++;
        }
        x.myInt[x.currentSize - count] = x.myInt[x.currentSize -count] -1;

        if (x.myInt[0] == 0)
        {
               for (int i = 0; i < x.currentSize; i++)                      //case for if the next digit is 0
                {
                    int temp = x.myInt[i+1];
                    x.myInt[i] = temp;  
                }

                x.resize(x.currentSize);                                    //resize if needed
                --x.currentSize;
        }
    }
    else
    x.myInt[x.currentSize -1] = x.myInt[x.currentSize -1] - 1;              
    return x;                                   //decrement and return
}
//post decrement
MyInt operator-- ( MyInt& x, int)
{
    MyInt temp = x;
    if (x.myInt[x.currentSize -1] == 0)
    {
        int count = 1;
        for (int i = x.currentSize -1; x.myInt[i] == 0; i--)
        {
            x.myInt[i] = 9;
            count++;
        }
        x.myInt[x.currentSize - count] = x.myInt[x.currentSize -count] -1;

        if (x.myInt[0] == 0)
        {
               for (int i = 0; i < x.currentSize; i++)
                {
                    int temp = x.myInt[i+1];                        //case for if the next digit is 0
                    x.myInt[i] = temp;  
                }

                x.resize(x.currentSize);                                    //resize if needed
                --x.currentSize;
        }
    }
    else
    x.myInt[x.currentSize -1] = x.myInt[x.currentSize -1] - 1;                          //normal case
    return temp;                                                                    //decrement and return original val
}

MyInt::~MyInt()
{
    delete [] myInt;                            //destructor
}


// Tiffany Redd
// CMP SCI 2250
// Project 1
// To demonstrate the use array manipulation with pointers and the use of multiple functions.

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void initialize_array(int [], int);
void print_array(const int [], int);
void swap(int *, int *);
void sort_array(int *, int);
void array_war(int *, int, int *, int);

// Function to shuffle the placement of the values from the initialized array.
int *shuffle_array(const int array[], int size)
{
	int *tempArray = nullptr;

	tempArray = new int[size];

	for (int i = 0; i < size; i++)
		tempArray[i] = array[i];

	unsigned seed = time(0);
	srand(seed);

	for (int i = size - 1; i >= 0; i--)
	{
		int j = rand() % (i + 1);
		swap(&tempArray[i], &tempArray[j]);
	}
	return tempArray;
}

// Function to identify the odd values from the shuffled array.
int *createOddArray(const int array[], int size, int &oddSize)
{
	int *tempOddArray = nullptr;

	oddSize = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 != 0)
			oddSize++;
	}

	tempOddArray = new int [oddSize];
	int count = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 != 0)
			tempOddArray[count++] = array[i];
	}
	return tempOddArray;
}

// Function to identify the even values from the shuffled array.
int *createEvenArray(const int array[], int size, int &evenSize)
{
	int *tempEvenArray = nullptr;

	evenSize = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 == 0)
			evenSize++;
	}

	tempEvenArray = new int [evenSize];
	int count = 0;

	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 == 0)
			tempEvenArray[count++] = array[i];
	}
	return tempEvenArray;
}

// Main function
int main() {

	int size;

	cout << "Please enter the size of the array between 1 and 52: ";
	cin >> size;

	while (size < 1|| size > 52){
		cout << "Invalid size. Please try again. \n";
		cout << "Please enter the size of the array between 1 and 52: ";
		cin >> size;
	}

	int *array = nullptr;
	array = new int [size];

	initialize_array(array, size);	// First call to initialize array.

	cout << "Original array is: [ ";
	print_array(array, size);	// First print_array with original array contents.
	cout << "]" << endl;

	initialize_array(array, size);	// Second call to initialize array.

	int *shuffle = shuffle_array(array, size);

	cout << "Shuffled array is: [ ";
	print_array(shuffle, size);	// Second print_array with shuffled array contents.
	cout << "]" << endl;

	int oddNumb;
	int *oddArray = createOddArray(shuffle, size, oddNumb);

	cout << "After call to createOddArray, oddArray is: [ ";
	print_array(oddArray, oddNumb);	// Third print_array with shuffled array contents.
	cout << "]" << endl;

	int evenNumb;
	int *evenArray = createEvenArray(shuffle, size, evenNumb);

	cout << "After call to createEvenArray, evenArray is: [ ";
	print_array(evenArray, evenNumb);	// Fourth print_array with shuffled array contents.
	cout << "]" << endl;

	array_war(oddArray, oddNumb, evenArray, evenNumb);

	delete [] oddArray;	// Free the dynamic memory.
	delete [] evenArray;
	oddArray = nullptr;	// Set the pointers to 0.
	evenArray = nullptr;
	return 0;
}
// Header definitions.
void initialize_array(int array[], int arraySize)	// Initialize the array.
{
	 for(int i = 0; i < arraySize; i++)
		 array[i] = i;
}
void print_array(const int array[], int arraySize)	// Print the contents of the array.
{
	for (int i = 0; i < arraySize; i++)
		cout << array[i] << " ";
}
void swap(int *a, int *b)	// Swaps parameters.
{
	int temp = *a;
	*a = *b;
	*b = temp;
}
void sort_array(int *array, int arraySize)	// Sort the contents of array_war from smallest value to largest value.
{
	int minIndex;

	for (int i = 0; i < arraySize - 1; i++)
	{
		minIndex = i;
		for (int index = i + 1; index < arraySize; index++)
		{
			if (array[index] < array[minIndex])
			{
				minIndex = index;
			}
		}
		swap(&array[minIndex], &array[i]);
	}
}
void array_war(int *odd, int oddSize, int *even, int evenSize)	// Compare the values between oddArray and evenArray for the array fight.
{
	int size;
	int count = 0, i = 0;

	if (oddSize > evenSize)
		size = oddSize;
	else
		size = evenSize;

	int results[size];

	for (i = 0; i < oddSize && i < evenSize; i++)
	{
		if (odd[i] > even[i])
			results[count++] = odd[i];
		else
			results[count++] = even[i];
	}

	if (i == oddSize)
	{
		for (; i < evenSize; i++)
			results[count++] = even[i];
	}
	else
	{
		for (; i < oddSize; i++)
			results[count++] = odd[i];
	}

	cout << "ArrayFight winners were: [ ";
	print_array(results, size);	// Print the results of the fight between oddArray and evenArray.
	cout << "]" << endl;

	sort_array(results, size);

	cout << "Sorted ArrayFight winners were: [ ";
	print_array(results, size);	// Print the sorted results from smallest to largest values from the ArrayFight.
	cout << "]" << endl;
}

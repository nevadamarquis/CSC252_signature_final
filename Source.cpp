#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

const int DATA_SIZE = 1000;
const int VALUE_RANGE = 1000;


// Sorts the array of integers in ascending order using selection sort algorithm
void selection_sort(int* values, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int min_index = i;

        for (int j = i + 1; j < size; j++)
        {
            if (values[j] < values[min_index])
            {
                min_index = j;
            }
        }

        if (min_index != i)
        {
            int temp = values[i];
            values[i] = values[min_index];
            values[min_index] = temp;
        }
    }
}

// Performs a binary search for the key in the sorted array of integers
bool binary_search_recursive(int* values, int key, int start, int end)
{
    if (start > end)
    {
        return false;
    }

    int middle = start + (end - start) / 2;

    if (values[middle] == key)
    {
        return true;
    }
    else if (key < values[middle])
    {
        return binary_search_recursive(values, key, start, middle - 1);
    }
    else
    {
        return binary_search_recursive(values, key, middle + 1, end);
    }
}

// Wrapper function for binary search that initializes the start and end indices
bool binary_search(int* values, int key, int size)
{
    return binary_search_recursive(values, key, 0, size - 1);
}

// Writes the array of integers to a binary file
void writeBinary(string filename, int* values, int length)
{
    ofstream output(filename, ios::binary);

    if (!output)
    {
        return;
    }

    output.write(reinterpret_cast<char*>(values), length * sizeof(int));
    output.close();
}

// Creates a binary file with random integer values, ensuring the first two values are 0 and 999
void createBinaryFile(string filename)
{
    int* values = new int[DATA_SIZE];

    
    values[0] = 0;
    values[1] = 999;

    for (int i = 2; i < DATA_SIZE; i++)
    {
        values[i] = rand() % VALUE_RANGE;
    }

    writeBinary(filename, values, DATA_SIZE);

    delete[] values;
}

// Class responsible
class BinaryReader
{
public:
    BinaryReader(string filename);
    ~BinaryReader();
    int* getValues();
    int getSize();
    void readValues(string filename);

private:
    int* values;
    int size;
};

// Constructor that initializes the values and size, and reads the values from the specified binary file
BinaryReader::BinaryReader(string filename)
{
    values = nullptr;
    size = 0;
    readValues(filename);
}

// Destructor that deallocates the memory used for storing the values
BinaryReader::~BinaryReader()
{
    delete[] values;
}

// Getter for the values array
int* BinaryReader::getValues()
{
    return values;
}

// Getter for the size of the values array
int BinaryReader::getSize()
{
    return size;
}

// Reads the integer values from the specified binary file and stores them in the values array, updating the size accordingly
void BinaryReader::readValues(string filename)
{
    ifstream input(filename, ios::binary);

    if (!input)
    {
        values = nullptr;
        size = 0;
        return;
    }

    input.seekg(0, ios::end);
    streampos file_size = input.tellg();
    input.seekg(0, ios::beg);

    size = static_cast<int>(file_size / sizeof(int));

    delete[] values;
    values = new int[size];

    input.read(reinterpret_cast<char*>(values), size * sizeof(int));
    input.close();
}

// Abstract base class for analyzing the integer values read from the binary file, providing a common interface for different types of analysis
class Analyzer
{
public:
    Analyzer(int* values, int size);
    virtual ~Analyzer();
    int* cloneValues(int* values, int length);
    virtual string analyze() = 0;

protected:
    int* values;
    int size;
};

// Constructor that initializes the values and size by cloning the input values array
Analyzer::Analyzer(int* values, int size)
{
    this->size = size;
    this->values = cloneValues(values, size);
}

// Destructor that deallocates the memory used for storing the cloned values
Analyzer::~Analyzer()
{
    delete[] values;
}

// Clones the input values array by creating a new array and copying the values, returning a pointer to the cloned array
int* Analyzer::cloneValues(int* values, int length)
{
    int* copy = new int[length];

    for (int i = 0; i < length; i++)
    {
        copy[i] = values[i];
    }

    return copy;
}

// Derived class that analyzes the integer values to count the number of duplicated values, implementing the analyze method to perform the analysis and return a string result
class DuplicatesAnalyser : public Analyzer
{
public:
    DuplicatesAnalyser(int* values, int size);
    string analyze() override;
};

// Constructor that initializes the DuplicatesAnalyser by calling the base class constructor to clone the input values array
DuplicatesAnalyser::DuplicatesAnalyser(int* values, int size)
    : Analyzer(values, size)
{
}

// Analyzes the integer values to count the number of duplicated values by first counting the frequency of each value and then counting how many values have a frequency greater than 1, 
//returning a string that indicates the number of duplicated values found in the input array
string DuplicatesAnalyser::analyze()
{
    int frequencies[VALUE_RANGE] = { 0 };

    for (int i = 0; i < size; i++)
    {
        if (values[i] >= 0 && values[i] < VALUE_RANGE)
        {
            frequencies[values[i]]++;
        }
    }

    int duplicated_values = 0;

    for (int i = 0; i < VALUE_RANGE; i++)
    {
        if (frequencies[i] > 1)
        {
            duplicated_values++;
        }
    }

    return "There were " + to_string(duplicated_values) + " duplicated values";
}

// Derived class that analyzes the integer values to count the number of missing values, implementing the analyze method to perform the analysis and return a string result
class MissingAnalyser : public Analyzer
{
public:
    MissingAnalyser(int* values, int size);
    string analyze() override;
};

// Constructor that initializes the MissingAnalyser by calling the base class constructor
MissingAnalyser::MissingAnalyser(int* values, int size)
    : Analyzer(values, size)
{
}

// Analyzes the integer values to count the number of missing values by first marking which values are present in the input array and then counting how many values in the defined range are not present
string MissingAnalyser::analyze()
{
    bool present[VALUE_RANGE] = { false };

    for (int i = 0; i < size; i++)
    {
        if (values[i] >= 0 && values[i] < VALUE_RANGE)
        {
            present[values[i]] = true;
        }
    }
    // Count how many values in the defined range are not present in the input array
    int missing_values = 0;

    for (int i = 0; i < VALUE_RANGE; i++)
    {
        if (!present[i])
        {
            missing_values++;
        }
    }

    return "There were " + to_string(missing_values) + " missing values";
}

// Derived class that analyzes the integer values to count how many random values can be found using binary search, implementing the analyze method to perform the analysis and return a string result
class SearchAnalyzer : public Analyzer
{
public:
    SearchAnalyzer(int* values, int size);
    string analyze() override;
};

// Constructor that initializes the SearchAnalyzer by calling the base class constructor
SearchAnalyzer::SearchAnalyzer(int* values, int size)
    : Analyzer(values, size)
{
    selection_sort(this->values, this->size);
}

// Analyzes the integer values by performing binary search for 100 random values and counting how many of those values are found in the input array, returning a string that indicates the number of found values out of 100
string SearchAnalyzer::analyze()
{
    int found_count = 0;

    for (int i = 0; i < 100; i++)
    {
        int random_value = rand() % VALUE_RANGE;

        if (binary_search(values, random_value, size))
        {
            found_count++;
        }
    }

    return "There were " + to_string(found_count)
        + " out of 100 random values found";
}

// Derived class that analyzes the integer values to calculate and report various statistics such as minimum, maximum, mean, median, and mode, implementing the analyze method to perform the analysis and return a formatted string result
class StatisticsAnalyser : public Analyzer
{
public:
    StatisticsAnalyser(int* values, int size);
    string analyze() override;
};

// Constructor that initializes the StatisticsAnalyser by calling the base class constructor
StatisticsAnalyser::StatisticsAnalyser(int* values, int size)
    : Analyzer(values, size)
{
}

// Analyzes the integer values to calculate and report various statistics including minimum, maximum, mean, median, and mode by first sorting the values and then performing the necessary calculations to determine each statistic, returning a formatted string that presents the results of the analysis
string StatisticsAnalyser::analyze()
{
    selection_sort(values, size);

    int minimum = values[0];
    int maximum = values[size - 1];

    int sum = 0;
    for (int i = 0; i < size; i++)
    {
        sum += values[i];
    }

    double mean = static_cast<double>(sum) / size;

    double median = 0.0;
    if (size % 2 == 1)
    {
        median = values[size / 2];
    }
    else
    {
        int right_middle = size / 2;
        int left_middle = right_middle - 1;
        median = (values[left_middle] + values[right_middle]) / 2.0;
    }

    int mode_value = values[0];
    int mode_count = 1;

    int current_value = values[0];
    int current_count = 1;

    for (int i = 1; i < size; i++)
    {
        if (values[i] == current_value)
        {
            current_count++;
        }
        else
        {
            if (current_count > mode_count)
            {
                mode_count = current_count;
                mode_value = current_value;
            }

            current_value = values[i];
            current_count = 1;
        }
    }

    if (current_count > mode_count)
    {
        mode_count = current_count;
        mode_value = current_value;
    }

    // Format the output string with the calculated statistics, ensuring proper formatting for mean and median values, and returning the final result as a string
    ostringstream output;
    output << "The minimum value is " << minimum << endl;
    output << "The maximum value is " << maximum << endl;
    output << fixed << setprecision(6);
    output << "The mean value is " << mean << endl;

    output.unsetf(ios::floatfield);
    output << "The median value is ";
    if (median == static_cast<int>(median))
    {
        output << static_cast<int>(median) << endl;
    }
    else
    {
        output << fixed << setprecision(1) << median << endl;
        output.unsetf(ios::floatfield);
    }

    output << "The mode value is " << mode_value
        << " which occurred " << mode_count << " times";

    return output.str();
}

// Main function that serves as the entry point of the program, responsible for creating a binary file with random integer values, reading those values using the BinaryReader class, and then performing various analyses using the StatisticsAnalyser, DuplicatesAnalyser, MissingAnalyser, and SearchAnalyzer classes, finally outputting the results of each analysis to the console
int main()
{
    srand(static_cast<unsigned int>(time(0)));

    string filename = "data.bin";

    createBinaryFile(filename);

    BinaryReader reader(filename);

    if (reader.getValues() == nullptr || reader.getSize() == 0)
    {
        cout << "Error reading binary data." << endl;
        return 1;
    }

    StatisticsAnalyser statistics(reader.getValues(), reader.getSize());
    DuplicatesAnalyser duplicates(reader.getValues(), reader.getSize());
    MissingAnalyser missing(reader.getValues(), reader.getSize());
    SearchAnalyzer search(reader.getValues(), reader.getSize());

    cout << statistics.analyze() << endl;
    cout << duplicates.analyze() << endl;
    cout << missing.analyze() << endl;
    cout << search.analyze() << endl;

    return 0;
}
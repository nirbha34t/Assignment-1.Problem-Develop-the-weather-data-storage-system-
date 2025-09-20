#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;


    //WeatherRecord ADT

class WeatherRecord {
private:
    string date;        
    string city;        
    double temperature; 

public:
    WeatherRecord() : date(""), city(""), temperature(0.0) {}
    WeatherRecord(string d, string c, double t)
        : date(d), city(c), temperature(t) {}

    string getDate() const { return date; }
    string getCity() const { return city; }
    double getTemperature() const { return temperature; }
    void setTemperature(double t) { temperature = t; }

    string toString() const {
        return date + " | " + city + " | " + to_string(temperature) + "°C";
    }
};


    //WeatherDataStorage Class

class WeatherDataStorage {
private:
    vector<int> years;
    vector<string> cities;
    vector<vector<double>> data; 
    double sentinel;             

    int yearIndex(int year) const {
        for (size_t i = 0; i < years.size(); i++)
            if (years[i] == year) return static_cast<int>(i);
        return -1;
    }

    int cityIndex(const string &city) const {
        for (size_t i = 0; i < cities.size(); i++)
            if (cities[i] == city) return static_cast<int>(i);
        return -1;
    }

public:
    WeatherDataStorage(const vector<int> &yrs, const vector<string> &cts) {
        years = yrs;
        cities = cts;
        sentinel = -999.0; 
        data.resize(years.size(), vector<double>(cities.size(), sentinel));
    }

    
    void insert(const WeatherRecord &rec) {
        int yr = stoi(rec.getDate().substr(0, 4));
        int r = yearIndex(yr);
        int c = cityIndex(rec.getCity());
        if (r != -1 && c != -1)
            data[r][c] = rec.getTemperature();
    }

    
    void remove(const string &city, int year) {
        int r = yearIndex(year);
        int c = cityIndex(city);
        if (r != -1 && c != -1)
            data[r][c] = sentinel;
    }

    
    double retrieve(const string &city, int year) const {
        int r = yearIndex(year);
        int c = cityIndex(city);
        if (r != -1 && c != -1)
            return data[r][c];
        return sentinel;
    }

    
    void populateArray(double value) {
        for (size_t r = 0; r < data.size(); r++)
            for (size_t c = 0; c < data[r].size(); c++)
                data[r][c] = value;
    }

    
    void rowMajorAccess() const {
        cout << "\nRow-major order:\n";
        for (size_t r = 0; r < data.size(); r++) {
            for (size_t c = 0; c < data[r].size(); c++)
                cout << setw(8) << data[r][c] << " ";
            cout << "\n";
        }
    }

    
    void columnMajorAccess() const {
        cout << "\nColumn-major order:\n";
        for (size_t c = 0; c < cities.size(); c++) {
            for (size_t r = 0; r < years.size(); r++)
                cout << setw(8) << data[r][c] << " ";
            cout << "\n";
        }
    }

    
    void handleSparseData() const {
        cout << "\nSparse data (year, city, temperature):\n";
        for (size_t r = 0; r < years.size(); r++) {
            for (size_t c = 0; c < cities.size(); c++) {
                if (data[r][c] != sentinel)
                    cout << years[r] << " | " << cities[c]
                         << " | " << data[r][c] << "°C\n";
            }
        }
    }

    
    void analyzeComplexity() const {
        cout << "\n--- Complexity Analysis ---\n";
        cout << "Insert: O(1)\n";
        cout << "Delete: O(1)\n";
        cout << "Retrieve: O(1)\n";
        cout << "Row/Column Access: O(R*C)\n";
        cout << "Space (dense): O(R*C)\n";
        cout << "Space (sparse): O(NZ), NZ = non-empty records\n";
    }
};


    //Main Program

int main() {
    vector<int> years = {2023, 2024, 2025};
    vector<string> cities = {"Delhi", "Mumbai", "Chennai"};

    WeatherDataStorage storage(years, cities);

    
    WeatherRecord r1("2023-06-15", "Delhi", 35.5);
    WeatherRecord r2("2024-01-20", "Mumbai", 28.1);
    WeatherRecord r3("2025-12-10", "Chennai", 30.0);

    storage.insert(r1);
    storage.insert(r2);
    storage.insert(r3);

    
    cout << "Temperature in Delhi (2023): "
         << storage.retrieve("Delhi", 2023) << "°C\n";

    
    storage.rowMajorAccess();
    storage.columnMajorAccess();

    
    storage.handleSparseData();

    
    storage.analyzeComplexity();

    return 0;
}


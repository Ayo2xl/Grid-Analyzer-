#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;

struct Data {   // to save multiple data points
        string date;
        double demand;
        string time;
    };

int main() {
    
    ifstream file("ercot_demand.csv"); // open input file

    if(!file) {
        cout << "Error opening file" << endl; // display error message
        return 1;
    }
// by addding

    vector<Data> datas;
    string line;

    string header;
    getline(file,header); // stores header line in header to essentially skip it.
     
    while(getline(file, line)) { //  read file line by line 
        stringstream ss(line); //stringstream to extract individual pieces.
        Data entry; //creates a record using data struct called entry  
        string period;
        string demand;

        getline(ss, period, ',');
        getline(ss,demand);
        //from data struct.
        entry.date = line.substr(0,10);
        entry.time = line.substr(11,2);
        entry.demand = stod(line.substr(14));

        datas.push_back(entry);

    }

    //check if for datat fill
    if(datas.empty()){
        cout << "No data found in the file. Can not Calculate." << endl;
        return 1;  //exit main function
    }

// Analyzing DATA 
//1.Total demand.
    double totalDemand = 0;
    for(int i = 0; i < datas.size(); i++) {
        totalDemand += datas[i].demand;
    }
    cout << "Total Demand Recorded: " << totalDemand << endl;


    //2. Average Demand;
    double averageDemand = totalDemand / datas.size();
    cout << "Average Demand Recorded: " << averageDemand << endl;


    //3.Peak Demand Recorded;
    double peakDemand = datas[0].demand;
    string peakDate = datas[0].date;
    string peakTime = datas[0].time;
    for(int i = 1; i < datas.size(); i++) {
        if(datas[i].demand > peakDemand) {
            peakDemand = datas[i].demand;
            peakDate = datas[i].date;
            peakTime = datas[i].time;
        }
    }
    cout << "Peak Demand Recorded: " << peakDemand << endl;

    //4. Lowest Demand Recorded;
    double lowestDemand = datas[0].demand;
    string lowestDate = datas[0].date;
    string lowestTime = datas[0].time;
    for(int i = 1; i < datas.size(); i++) {
        if(datas[i].demand < lowestDemand) {
            lowestDemand = datas[i].demand;
            lowestDate = datas[i].date;
            lowestTime = datas[i].time;
        }
    }
    cout << "Lowest Demand Recorded: " << lowestDemand << endl;

    //5 Date and Hour of Peak Demand Recorded;
    cout << "Date of Peak Demand Recorded: " << peakDate << endl;
    cout << "Time of Peak Demand Recorded: " << peakTime << endl;

    //6 Date and Hour of Lowest Demand Recorded;
    cout << "Date of Lowest Demand Recorded: " << lowestDate << endl;
    cout << "Time of Lowest Demand Recorded: " << lowestTime << endl;

    //7. Total number of data points recorded;
    int totalRecords = datas.size();
    cout << "Total Number of Data Points Recorded: " << totalRecords << endl;
}
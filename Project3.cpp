// Name: Haydyn Dudash
// File Name: project3.cpp
// Date: 28 October, 2026
// Program Description: Finds the shortest route between two airports using a circular array based queue.

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//strcut
struct Flight
{
	string start;
	string destination;
};

//queue methods
class Queue 
{
private:
    int* arr;
	int size, count, front, rear;

public:  //declaring queue methods
    Queue(int s = 6);
    ~Queue();

    void enqueue(int item);
    int dequeue();
    int peek();

    bool isEmpty();
    bool isFull();
    int getCount();
};
Queue::Queue(int s)
{
    size = s;
    arr = new int[size];
    front = 0;
    rear = -1;
    count = 0;
}
Queue::~Queue() {
    delete[] arr;
}
void Queue::enqueue(int item) {
    if (count < size)
    {
        rear = (rear + 1) % size;
        arr[rear] = item;
        count++;
    }
}
int Queue::dequeue() {
    if (count > 0)
    {
        int item = arr[front];
        front = (front + 1) % size;
        count--;
        return item;
    }
    else
    {
        return -1;
    }
}
int Queue::peek() {
    if (count > 0)
    {
        return arr[front];
    }
    else
    {
        return -1;
    }
}

bool Queue::isEmpty() {
    if (count == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool Queue::isFull() {
    if (count == size)
    {
        return true;
    }
    else
    {
        return false;
    }
}
int Queue::getCount() {
    return count;
}



//prototypes
void loadFlights();
void addAirport(string singleFlight);
int findAirportIndex(string airportCode);
bool findRoute(string startAirport, string destinationAirport);

string airports[20]; //can store up to 20 airports
int airportCount = 0; //keeps track of how many airports we have
Flight flights[20]; //can store up to 20 different flights
int flightCount = 0;//keeps track of how many flights we have

bool visited[20]; //keeps track of airports already discovered up to 20
int source[20]; //keeps track of which airport we came from


int main() {
    loadFlights();
    cout << "Welcome to Falcon Air Flight Route Finder!" << endl;

    string startAirport;
    string destinationAirport;

    cout << "Enter departure airport: ";
    cin >> startAirport;

    cout << "Enter destination airport: ";
    cin >> destinationAirport;

    if (findRoute(startAirport, destinationAirport)) //passes desired airports 
    {
        int path[20]; //holds route
        int pathCount = 0; //tracks num of airports

        int current = findAirportIndex(destinationAirport); 

        while (current != -1)
        {
            path[pathCount] = current; //save current airport index
            pathCount++;

            current = source[current]; // moves back to previous airport
        }

        cout << "Route: ";

        for (int i = pathCount - 1; i >= 0; i--) //decreasing loop
        {
            cout << airports[path[i]]; 

            if (i > 0) //prints arrow between airports
            {
                cout << " -> ";
            }
        }

        cout << endl;
        
    }
    else
    {
        cout << "No route found." << endl; //if no route found
    }
    return 0;
}


//loads flights fron txt file
void loadFlights() {
    ifstream inFile("flights.txt");
    string line;
    if (!inFile) //if file couldnt open
    {
        cout << "Error opening file" << endl;
        return;
    }
    
    while (getline(inFile, line)) {
        
        int pos1 = line.find(" "); //pos of split

        flights[flightCount].start = line.substr(0, pos1); //starting airport
        flights[flightCount].destination = line.substr(pos1 + 1); //ending airport

        addAirport(flights[flightCount].start); //adds aiports from start
        addAirport(flights[flightCount].destination); //adds airport from destination
        flightCount++;
    }
    inFile.close();
    
}
//adds flight to array
void addAirport(string singleFlight) {
    bool found = false;

    for (int i = 0; i < airportCount; i++)
    {
        if (airports[i] == singleFlight) { //if already found airport set true
            found = true;
        }
    }
    if (found == false && airportCount < 20)
    {
        airports[airportCount] = singleFlight; // if we havent already found that airport add
        airportCount++;//increment
    }
}
int findAirportIndex(string airportCode) {
    for (int i = 0; i < airportCount; i++) // search throuhg airports loaded
    {
        if (airports[i] == airportCode) //i
        {
            return i;  // returns its array index
        }
    }
    return -1; //doesnt exist in array
}
bool findRoute(string startAiport, string destinationAirport) {
    int startIndex = findAirportIndex(startAiport); //store array position of starting airport
    int destinationIndex = findAirportIndex(destinationAirport); //store array position of final airport

    if (startIndex == -1 || destinationIndex == -1) // check if airports exist
    {
        return false;
    }

    for (int i = 0; i < airportCount; i++) //reset every airport and sets to unvisited
    {
        visited[i] = false; //sets all airports to unvisited for second run
        source[i] = -1; //clears the stored airport
    }

    Queue q(airportCount); //creates queue to store airports

    visited[startIndex] = true; //starting index visited
    q.enqueue(startIndex); //adds index to queue

    while (!q.isEmpty()) { //search while queue isnt empty
        int current = q.dequeue(); //remove first airport and stores it

        if (current == destinationIndex) //compare current airport with destination
        {
            return true;
        }

        for (int i = 0; i < flightCount; i++) //checking all flight connections
        {
            if (flights[i].start == airports[current]) //findning flights leaving current
            {
                int nextIndex = findAirportIndex(flights[i].destination); //destination index

                if (nextIndex != -1 && visited[nextIndex] == false) //does it exist or been explored
                {
                    visited[nextIndex] = true; //mark visited
                    source[nextIndex] = current; // records previous airport
                    q.enqueue(nextIndex); // add airport to queue
                }
            }
        }
    }
    return false; //no route exists
}





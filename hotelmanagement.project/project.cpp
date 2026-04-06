#include <iostream>
#include <cstring>
#include <climits>
#include <fstream>

using namespace std;

const int MAX = 100; 
 //---------ROOM CLASS--------//
class Room{
public:
  int roomNumber;     //identify each room
  char roomType[30];  //type like single double
  float price;
  bool isBooked;   // true if booked, false if available

  Room(){   //constructor
    roomNumber = 0;
    strcpy(roomType, "Not Assigned");
    price = 0.0;
    isBooked = false;
  }

  void inputRoomDetails(){
    cout << "\nEnter Room Number: ";
    cin >> roomNumber;
    cout << "Enter Room Type: ";
    cin.ignore();       //remove leftover newline
    cin.getline(roomType, 30);   //read full sentence
    cout << "Enter Room Price: ";
    cin >> price;
    isBooked = false;
  }

  void displayRoomDetails(){
    cout << "\nRoom Number: " << roomNumber;
    cout << "\nRoom Type: " << roomType;
    cout << "\nRoom Price: " << price;
    cout << "\nBooked: " << (isBooked ? "Yes" : "No") <<endl;
    cout << "\n-------------------------";
  }
};

//-----------CUSTOMER CLASS---------//
class Customer{
public:
  char name[30];
  int roomNumber;
  int days;

  void inputCustomer(){
    cin.ignore();
    cout << "\nEnter Customer Name: ";
    cin.getline(name, 30);
    cout << "\nEnter Room Number: ";
    cin >> roomNumber;
    cout << "\nEnter Number of Days: ";
    cin >> days;
  }

  void displayCustomer(){
    cout << "\nCustomer Name: " << name;
    cout << "\nRoom Number: "<< roomNumber;
    cout << "\nDays: " << days;
    cout << "\n-----------------";
  }
};

//-----------ROOM MANAGEMENT CLASS--------------//
  class RoomManager {
    Room rooms[MAX];    //create an array
    int count;   //current number of rooms entered

  public:
    RoomManager() {count = 0;}

  //ADD NEW ROOM
  void addRoom(){
    if(count>=MAX){
      cout << "\nRoom limit reached!";
      return;
    }
    Room r;     //temporary room obj
    r.inputRoomDetails();
    rooms[count++] = r;    //store the room in the array
    cout << "\nRoom added successfully!";
  }

  //DISPLAY ALL ROOMS
  void displayAllRooms(){
    if(count == 0){
      cout << "\nNo rooms available!";
      return;
    }
    cout << "\n---All Rooms----";
    for(int i=0; i<count; i++){
      rooms[i].displayRoomDetails();
      cout <<"----------------------\n";
    }
  }

  //SEARCH FOR A ROOM
  void searchRoom(){
    int num;
    cout << "\nEnter Room Number to Search: ";
    cin >> num;
    for(int i=0; i<count; i++){
      if(rooms[i].roomNumber == num){
        cout << "\nRoom Found!";
        rooms[i].displayRoomDetails();
        return;
      }
    }
    cout << "\nRoom not found!";
  }

  //DELETE ROOM
  void deleteRoom(){
    int num;
    cout << "\nEnter Room Number to Delete: ";
    cin >> num;
    for(int i=0; i<count; i++){
      if(rooms[i].roomNumber == num){
        //shift elements left
        for(int j=i; j<count-1; j++){
          rooms[j] = rooms[j+1]; //copy the right element into current slot
        }
        count--;
        cout << "\nRoom deleted successfully!";
        return;
      }
    }
    cout << "\nRoom not found!";
  }

  int bookRoom(int num){
      for(int i=0; i<count; i++){
        if(rooms[i].roomNumber == num && !rooms[i].isBooked){
          rooms[i].isBooked = true;
          cout << "\nRoom Booked Successfully!";
          return 1;
        }
      }
      return 0;
    }
    int isRoomAvailable(int num){   //check room is available
      for(int i=0; i<count; i++){
        if(rooms[i].roomNumber == num && !rooms[i].isBooked)
        return 1;   //available
      }
      return 0;   //not available
    }
 };
 
 //-----------WAITING LIST(QUEUE)--------------//
 class Waitinglist{
  string queue[MAX];
  int front, rear;

 public:
  Waitinglist(){ //constructor
    front = -1;  //empty queue
    rear = -1;
  } 

  void enqueue(string name){ //add to waiting list
    if(rear == MAX -1){
      cout << "\nWaiting list is full!";
      return;
    }
    if(front == -1) //empty
    front = 0;     //set as first element
    queue[++rear] = name;
    cout << "\nAdded to Waiting list!";
  }

  void dequeue(){ //remove from waiting list
    if(front == -1 || front > rear){
      cout << "\nWaiting list is empty!";
      return;
    }
    cout << "\nRemoved: " << queue[front++];
  }

  void display(){
    if(front == -1 || front > rear){
      cout << "\nNo one in waiting list!";
      return;
    }
    cout << "\n--------Waiting list--------";
    for(int i = front; i<=rear; i++){
      cout << "\n" << queue[i];
    }
  }

 };

 //---------BILLING MODULE-------//
 class Billing{   //connect with customer class
 public:
  float calculateBill(float price, int days){
    return price * days;
  }
  void generateBill(Customer c, float price){
    float total = calculateBill(price, c.days);
    cout << "\n----BILL DETAILS----";
    cout << "\nCustomer: " << c.name;
    cout << "\nRoom No: " << c.roomNumber;
    cout << "\nDays: " << c.days;
    cout << "\nTotal Amount: Rs. " << total;
    cout << "\n--------------------";
  }
 };

 //-------------FILE HANDLING----------//
 void saveCustomerToFile(Customer c){
  ofstream file("Customer.txt");
  file << c.name << ", " << c.roomNumber << ", " << c.days << "\n";
  file.close();
}

void displayCustomerFromFile(){
  ifstream file("Customer.txt");
  string line;
  cout << "\n------Save Customer Record---------";
  while(getline(file, line)){
    cout << "\n" << line;
  }
  file.close();
}


//-------------MAIN SYSTEM------------//
int main(){
  RoomManager rm;
  Waitinglist wl;
  Billing bill;
  Customer c;
  int choice;
  
  do{
    cout << "\n----------ROOM MANAGEMENT SYSTEM----------";
    cout << "\n1. Add Room";
    cout << "\n2. Display All Rooms";
    cout << "\n3. Search Room";
    cout << "\n4. Delete Room";
    cout << "\n5. Book Room";
    cout << "\n6. Waiting List";
    cout << "\n7. Billing";
    cout << "\n8. Display Customers";
    cout << "\n9. Exit";
    cout << "\nEnter your choice: ";
    cin >> choice;

    switch(choice){
      case 1: rm.addRoom();
      break;
      case 2: rm.displayAllRooms();
      break;
      case 3: rm.searchRoom();
      break;
      case 4: rm.deleteRoom();
      break;

      case 5:
        c.inputCustomer();
        if(rm.bookRoom(c.roomNumber)){
          saveCustomerToFile(c);
          cout << "\nBooking Successful!";
        } else{
          cout << "\nRoom not available!";
          wl.enqueue(c.name);   //add to the queue
        }
        break;

       case 6:
        wl.display(); //all customers currently in waiting list
        break;
        
      case 7:
        cout << "\nEnter Room Price for Bill: ";
        float price;
        cin >> price;
        bill.generateBill(c, price);
        break;

      case 9: cout << "\nExiting..";
      break;
      default: cout << "\nInvaild choice!";
    }
  } while (choice != 9);
  return 0;
}
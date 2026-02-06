// ==================== INTELLIGENT COURSE SCHEDULING SYSTEM ====================
// Complete version with BST Search functionality
// Data Structures: Vector, Linked List, Queue, Priority Queue, Hash Table, BST, Graph

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#undef byte
#endif

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <algorithm>
#include <string>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <sstream>
#include <ctime>
#include <optional>

using namespace std;

// ==================== LINKED LIST IMPLEMENTATION ====================
template<typename T>
struct Node {
    T data;
    Node* next;
    Node(const T& val) : data(val), next(NULL) {}
};

template<typename T>
class DoublyLinkedList {
public:
    Node<T>* head;
    Node<T>* tail;
    int size;

    DoublyLinkedList() : head(NULL), tail(NULL), size(0) {}

    void insert(const T& val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    void display() {
        Node<T>* curr = head;
        while (curr) {
            cout << curr->data << " -> ";
            curr = curr->next;
        }
        cout << "NULL\n";
    }

    vector<T> getAllData() {
        vector<T> result;
        Node<T>* curr = head;
        while (curr) {
            result.push_back(curr->data);
            curr = curr->next;
        }
        return result;
    }

    ~DoublyLinkedList() {
        Node<T>* curr = head;
        while (curr) {
            Node<T>* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
};

// ==================== BST IMPLEMENTATION ====================
template<typename K, typename V>
struct BSTNode {
    K key;
    V value;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(K k, V v) : key(k), value(v), left(NULL), right(NULL) {}
};

template<typename K, typename V>
class BST {
private:
    BSTNode<K, V>* root;
    
    BSTNode<K, V>* insertHelper(BSTNode<K, V>* node, K key, V value) {
        if (!node) return new BSTNode<K, V>(key, value);
        if (key < node->key)
            node->left = insertHelper(node->left, key, value);
        else if (key > node->key)
            node->right = insertHelper(node->right, key, value);
        else
            node->value = value;
        return node;
    }
    
    BSTNode<K, V>* searchHelper(BSTNode<K, V>* node, K key) {
        if (!node || node->key == key) return node;
        if (key < node->key) return searchHelper(node->left, key);
        return searchHelper(node->right, key);
    }
    
    void inorderHelper(BSTNode<K, V>* node, vector<pair<K, V>>& result) {
        if (!node) return;
        inorderHelper(node->left, result);
        result.push_back(make_pair(node->key, node->value));
        inorderHelper(node->right, result);
    }

public:
    BST() : root(NULL) {}
    
    void insert(K key, V value) {
        root = insertHelper(root, key, value);
    }
    
    V* search(K key) {
        BSTNode<K, V>* node = searchHelper(root, key);
        return node ? &(node->value) : NULL;
    }
    
    vector<pair<K, V>> inorder() {
        vector<pair<K, V>> result;
        inorderHelper(root, result);
        return result;
    }
};

// ==================== DATA STRUCTURES ====================

struct Student {
    int id;
    string name;
    vector<int> courses;
    Student() : id(0), name("") {}
};

struct Course {
    int id;
    string name;
    int duration;
    int expectedStudents;
    int professor;
    set<int> students;
    vector<int> prerequisites;
    Course() : id(0), name(""), duration(0), expectedStudents(0), professor(0) {}
};

struct Room {
    int id;
    string name;
    int capacity;
    Room() : id(0), name(""), capacity(0) {}
};

struct TimeSlot {
    int slotId;
    string time;
    TimeSlot() : slotId(0), time("") {}
};

struct ActivityLog {
    string timestamp;
    string action;
    string details;

    string toString() const {
        return "[" + timestamp + "] " + action + " - " + details;
    }
};

struct CompareRoom {
    bool operator()(const Room& a, const Room& b) const {
        return a.capacity > b.capacity;
    }
};

// ==================== GLOBAL DATA ====================

map<int, Student> students;
map<int, Course> courses;
map<int, Room> rooms;
vector<TimeSlot> timeSlots;

BST<int, Student> studentBST;
BST<int, Course> courseBST;

map<int, int> courseTimeSlot;
map<int, int> courseRoom;
map<pair<int, int>, vector<int>> roomSchedule;

set<pair<int, int>> conflictGraph;
map<int, vector<int>> conflictAdj;
map<int, vector<int>> courseGraph;

DoublyLinkedList<ActivityLog> activityLog;

map<string, int> studentEmailHash;
map<string, int> courseNameHash;

// ==================== UTILITY FUNCTIONS ====================

string getCurrentTimestamp() {
    time_t now = time(0);
    tm* timeinfo = localtime(&now);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return string(buffer);
}

void logActivity(const string& action, const string& details) {
    ActivityLog log;
    log.timestamp = getCurrentTimestamp();
    log.action = action;
    log.details = details;
    activityLog.insert(log);
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

string intToString(int num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

int stringToInt(const string& str) {
    stringstream ss(str);
    int num;
    ss >> num;
    return num;
}

// ==================== IMPROVED CSV PARSING ====================

vector<string> parseCSVLine(const string& line) {
    vector<string> result;
    string current = "";
    bool inQuotes = false;
    
    string cleanLine = trim(line);
    if (cleanLine.length() >= 2 && cleanLine[0] == '"' && cleanLine[cleanLine.length()-1] == '"') {
        cleanLine = cleanLine.substr(1, cleanLine.length()-2);
    }
    
    for (size_t i = 0; i < cleanLine.length(); i++) {
        char c = cleanLine[i];
        
        if (c == '"') {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes) {
            result.push_back(trim(current));
            current = "";
        }
        else {
            current += c;
        }
    }
    
    result.push_back(trim(current));
    return result;
}

vector<int> parseSemicolonIntegers(const string& str) {
    vector<int> result;
    if (str.empty()) return result;
    
    stringstream ss(str);
    string item;
    
    while (getline(ss, item, ';')) {
        string trimmed = trim(item);
        if (!trimmed.empty()) {
            try {
                result.push_back(stringToInt(trimmed));
            } catch (...) {
                cout << "  Warning: Could not parse integer from: " << trimmed << endl;
            }
        }
    }
    
    return result;
}

// ==================== FILE HANDLING ====================

bool loadStudentsFromCSV(const string& filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Could not open file: " << filename << endl;
        return false;
    }

    string line;
    int lineNum = 0;
    int loadedCount = 0;
    bool firstLine = true;

    cout << "\n=== Loading Students from: " << filename << " ===" << endl;

    while (getline(file, line)) {
        lineNum++;
        
        if (firstLine) { 
            firstLine = false; 
            continue; 
        }
        
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }

        vector<string> tokens = parseCSVLine(line);
        
        if (tokens.size() < 2) {
            continue;
        }

        Student s;
        
        try {
            s.id = stringToInt(tokens[0]);
            s.name = tokens[1];
            
            if (tokens.size() >= 3 && !tokens[2].empty()) {
                s.courses = parseSemicolonIntegers(tokens[2]);
            }

            students[s.id] = s;
            studentBST.insert(s.id, s);
            studentEmailHash[s.name] = s.id;
            loadedCount++;
        }
        catch (const exception& e) {
            continue;
        }
    }

    file.close();
    cout << "Successfully loaded " << loadedCount << " students" << endl;
    logActivity("FILE_LOAD", "Loaded " + intToString(loadedCount) + " students");
    return loadedCount > 0;
}

bool loadCoursesFromCSV(const string& filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Could not open file: " << filename << endl;
        return false;
    }

    string line;
    int loadedCount = 0;
    bool firstLine = true;

    cout << "\n=== Loading Courses from: " << filename << " ===" << endl;

    while (getline(file, line)) {
        if (firstLine) { 
            firstLine = false; 
            continue; 
        }
        
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }

        vector<string> tokens = parseCSVLine(line);
        
        if (tokens.size() < 4) {
            continue;
        }

        Course c;
        try {
            c.id = stringToInt(tokens[0]);
            c.name = tokens[1];
            c.expectedStudents = stringToInt(tokens[2]);
            c.professor = stringToInt(tokens[3]);
            c.duration = 1;

            if (tokens.size() >= 5 && !tokens[4].empty()) {
                c.prerequisites = parseSemicolonIntegers(tokens[4]);
            }

            courses[c.id] = c;
            courseBST.insert(c.id, c);
            courseNameHash[c.name] = c.id;
            loadedCount++;
        }
        catch (const exception& e) {
            continue;
        }
    }

    file.close();
    cout << "Successfully loaded " << loadedCount << " courses" << endl;
    logActivity("FILE_LOAD", "Loaded " + intToString(loadedCount) + " courses");
    return loadedCount > 0;
}

bool loadRoomsFromCSV(const string& filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Could not open file: " << filename << endl;
        return false;
    }

    string line;
    int loadedCount = 0;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { 
            firstLine = false; 
            continue; 
        }
        
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }

        vector<string> tokens = parseCSVLine(line);
        
        if (tokens.size() < 3) continue;

        Room r;
        try {
            r.id = stringToInt(tokens[0]);
            r.name = tokens[1];
            r.capacity = stringToInt(tokens[2]);

            rooms[r.id] = r;
            loadedCount++;
        }
        catch (const exception& e) {
            continue;
        }
    }

    file.close();
    cout << "Successfully loaded " << loadedCount << " rooms" << endl;
    logActivity("FILE_LOAD", "Loaded " + intToString(loadedCount) + " rooms");
    return loadedCount > 0;
}

bool loadTimeSlotsFromCSV(const string& filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "ERROR: Could not open file: " << filename << endl;
        return false;
    }

    string line;
    int loadedCount = 0;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { 
            firstLine = false; 
            continue; 
        }
        
        if (line.empty() || line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }

        vector<string> tokens = parseCSVLine(line);
        
        if (tokens.size() < 2) continue;

        TimeSlot ts;
        try {
            ts.slotId = stringToInt(tokens[0]);
            ts.time = tokens[1];

            timeSlots.push_back(ts);
            loadedCount++;
        }
        catch (const exception& e) {
            continue;
        }
    }

    file.close();
    cout << "Successfully loaded " << loadedCount << " time slots" << endl;
    logActivity("FILE_LOAD", "Loaded " + intToString(loadedCount) + " timeslots");
    return loadedCount > 0;
}

bool loadFromCurrentFolder() {
    cout << "\n=== Loading CSV files from current folder ===" << endl;
    bool s = loadStudentsFromCSV("students.csv");
    bool c = loadCoursesFromCSV("courses.csv");
    bool r = loadRoomsFromCSV("rooms.csv");
    bool t = loadTimeSlotsFromCSV("timeslots.csv");
    
    cout << "\nLoad Results:" << endl;
    cout << "Students: " << (s ? "SUCCESS" : "FAILED") << endl;
    cout << "Courses: " << (c ? "SUCCESS" : "FAILED") << endl;
    cout << "Rooms: " << (r ? "SUCCESS" : "FAILED") << endl;
    cout << "Timeslots: " << (t ? "SUCCESS" : "FAILED") << endl;
    
    return (s && c && r && t);
}

#ifdef _WIN32
string openFileDialog(const char* filter) {
    OPENFILENAMEA ofn;
    char fileName[MAX_PATH] = "";
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    ofn.lpstrDefExt = "";
    
    if (GetOpenFileNameA(&ofn)) {
        return string(fileName);
    }
    return "";
}
#else
string openFileDialog(const char* filter) {
    FILE* pipe = popen("zenity --file-selection --file-filter='*.csv' 2>/dev/null", "r");
    if (!pipe) return "";
    
    char buffer[512];
    string result = "";
    if (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        result = buffer;
        if (!result.empty() && result[result.length()-1] == '\n') {
            result.erase(result.length()-1);
        }
    }
    pclose(pipe);
    return result;
}
#endif

bool loadFromBrowse() {
    cout << "\n=== Browse for CSV files ===" << endl;
    
    cout << "Select students.csv file..." << endl;
    string studentsFile = openFileDialog("CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0");
    if (studentsFile.empty()) {
        cout << "File selection cancelled." << endl;
        return false;
    }
    
    cout << "Select courses.csv file..." << endl;
    string coursesFile = openFileDialog("CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0");
    if (coursesFile.empty()) return false;
    
    cout << "Select rooms.csv file..." << endl;
    string roomsFile = openFileDialog("CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0");
    if (roomsFile.empty()) return false;
    
    cout << "Select timeslots.csv file..." << endl;
    string timeslotsFile = openFileDialog("CSV Files (*.csv)\0*.csv\0All Files (*.*)\0*.*\0");
    if (timeslotsFile.empty()) return false;
    
    bool s = loadStudentsFromCSV(studentsFile);
    bool c = loadCoursesFromCSV(coursesFile);
    bool r = loadRoomsFromCSV(roomsFile);
    bool t = loadTimeSlotsFromCSV(timeslotsFile);
    
    return (s && c && r && t);
}

void initializeDefaultTimeSlots() {
    if (timeSlots.empty()) {
        const char* times[] = {
            "Mon 9:00-10:00", "Mon 10:00-11:00", "Mon 11:00-12:00",
            "Tue 9:00-10:00", "Tue 10:00-11:00", "Tue 11:00-12:00",
            "Wed 9:00-10:00", "Wed 10:00-11:00", "Wed 11:00-12:00"
        };

        for (int i = 0; i < 9; i++) {
            TimeSlot ts;
            ts.slotId = i;
            ts.time = times[i];
            timeSlots.push_back(ts);
        }
    }
}

// ==================== SCHEDULING ALGORITHMS ====================

void buildConflictGraph() {
    conflictGraph.clear();
    conflictAdj.clear();

    for (map<int, Student>::iterator it = students.begin(); it != students.end(); it++) {
        vector<int>& enrolledCourses = it->second.courses;

        for (size_t i = 0; i < enrolledCourses.size(); i++) {
            for (size_t j = i + 1; j < enrolledCourses.size(); j++) {
                int c1 = enrolledCourses[i];
                int c2 = enrolledCourses[j];
                if (c1 > c2) swap(c1, c2);

                if (conflictGraph.find(make_pair(c1, c2)) == conflictGraph.end()) {
                    conflictGraph.insert(make_pair(c1, c2));
                    conflictAdj[c1].push_back(c2);
                    conflictAdj[c2].push_back(c1);
                }
            }
        }
    }
    
    cout << "Conflict graph built with " << conflictGraph.size() << " edges." << endl;
}

void buildCourseGraph() {
    for (map<int, Course>::iterator it = courses.begin(); it != courses.end(); it++) {
        for (size_t i = 0; i < it->second.prerequisites.size(); i++) {
            courseGraph[it->first].push_back(it->second.prerequisites[i]);
        }
    }
}

void welshPowellColoring() {
    courseTimeSlot.clear();

    vector<pair<int, int>> degreeList;
    for (map<int, Course>::iterator it = courses.begin(); it != courses.end(); it++) {
        int cid = it->first;
        int degree = (int)conflictAdj[cid].size();
        degreeList.push_back(make_pair(degree, cid));
    }
    sort(degreeList.rbegin(), degreeList.rend());

    map<int, int> color;

    for (size_t i = 0; i < degreeList.size(); i++) {
        int cid = degreeList[i].second;
        set<int> usedColors;

        for (size_t j = 0; j < conflictAdj[cid].size(); j++) {
            int neighbor = conflictAdj[cid][j];
            if (color.find(neighbor) != color.end()) {
                usedColors.insert(color[neighbor]);
            }
        }

        int assignedColor = 0;
        while (usedColors.find(assignedColor) != usedColors.end()) {
            assignedColor++;
        }

        if (assignedColor < (int)timeSlots.size()) {
            color[cid] = assignedColor;
            courseTimeSlot[cid] = assignedColor;
        }
    }
    
    cout << "Time slots assigned using Welsh-Powell coloring." << endl;
}

void allocateRoomsWithHeap() {
    courseRoom.clear();
    roomSchedule.clear();

    map<int, vector<int>> slotCourses;
    for (map<int, int>::iterator it = courseTimeSlot.begin(); it != courseTimeSlot.end(); it++) {
        slotCourses[it->second].push_back(it->first);
    }

    for (map<int, vector<int>>::iterator it = slotCourses.begin(); it != slotCourses.end(); it++) {
        int slot = it->first;
        vector<int> coursesAtSlot = it->second;

        for (size_t i = 0; i < coursesAtSlot.size(); i++) {
            for (size_t j = i + 1; j < coursesAtSlot.size(); j++) {
                if (courses[coursesAtSlot[i]].expectedStudents <
                    courses[coursesAtSlot[j]].expectedStudents) {
                    swap(coursesAtSlot[i], coursesAtSlot[j]);
                }
            }
        }

        priority_queue<Room, vector<Room>, CompareRoom> minHeap;
        set<int> usedRooms;

        for (map<int, Room>::iterator rit = rooms.begin(); rit != rooms.end(); rit++) {
            minHeap.push(rit->second);
        }

        for (size_t c = 0; c < coursesAtSlot.size(); c++) {
            int cid = coursesAtSlot[c];
            bool allocated = false;
            vector<Room> tempRooms;

            while (!minHeap.empty() && !allocated) {
                Room smallest = minHeap.top();
                minHeap.pop();
                tempRooms.push_back(smallest);

                if (smallest.capacity >= courses[cid].expectedStudents &&
                    usedRooms.find(smallest.id) == usedRooms.end()) {
                    courseRoom[cid] = smallest.id;
                    usedRooms.insert(smallest.id);
                    roomSchedule[make_pair(smallest.id, slot)].push_back(cid);
                    allocated = true;
                }
            }

            for (size_t tr = 0; tr < tempRooms.size(); tr++) {
                minHeap.push(tempRooms[tr]);
            }
        }
    }
    
    cout << "Rooms allocated using priority queue (heap)." << endl;
}

void updateCourseEnrollments() {
    for (map<int, Student>::iterator it = students.begin(); it != students.end(); it++) {
        for (size_t c = 0; c < it->second.courses.size(); c++) {
            int cid = it->second.courses[c];
            if (courses.find(cid) != courses.end()) {
                courses[cid].students.insert(it->first);
            }
        }
    }
    cout << "Course enrollments updated." << endl;
}

void saveTimetableToFile() {
    ofstream outFile("timetable_output.txt");

    outFile << "====================================================================\n";
    outFile << "INTELLIGENT COURSE SCHEDULING SYSTEM - TIMETABLE\n";
    outFile << "Generated: " << getCurrentTimestamp() << "\n";
    outFile << "====================================================================\n\n";

    map<int, vector<int>> slotCourses;
    for (map<int, int>::iterator it = courseTimeSlot.begin(); it != courseTimeSlot.end(); it++) {
        slotCourses[it->second].push_back(it->first);
    }

    outFile << "TIME SLOT SCHEDULE\n";
    outFile << "====================================================================\n";
    outFile << left << setw(25) << "TIME SLOT" << setw(12) << "COURSE ID"
        << setw(25) << "COURSE NAME" << setw(15) << "ROOM" << "ENROLLED\n";
    outFile << "--------------------------------------------------------------------\n";

    for (map<int, vector<int>>::iterator it = slotCourses.begin(); it != slotCourses.end(); it++) {
        int slot = it->first;
        vector<int>& coursesAtSlot = it->second;

        for (size_t i = 0; i < coursesAtSlot.size(); i++) {
            int cid = coursesAtSlot[i];
            outFile << left << setw(25) << timeSlots[slot].time
                << setw(12) << cid
                << setw(25) << courses[cid].name;

            if (courseRoom.find(cid) != courseRoom.end()) {
                int rid = courseRoom[cid];
                outFile << setw(15) << rooms[rid].name;
            } else {
                outFile << setw(15) << "UNALLOCATED";
            }
            
            outFile << courses[cid].students.size() << "\n";
        }
    }

    outFile << "\n\nCONFLICT ANALYSIS\n";
    outFile << "====================================================================\n";
    for (map<int, vector<int>>::iterator it = conflictAdj.begin(); it != conflictAdj.end(); it++) {
        if (!it->second.empty()) {
            outFile << "Course " << it->first << " (" << courses[it->first].name << ") conflicts with: ";
            for (size_t i = 0; i < it->second.size(); i++) {
                if (i > 0) outFile << ", ";
                outFile << it->second[i];
            }
            outFile << "\n";
        }
    }

    outFile << "\n\nSTATISTICS\n";
    outFile << "====================================================================\n";
    outFile << "Total Students: " << students.size() << "\n";
    outFile << "Total Courses: " << courses.size() << "\n";
    outFile << "Total Rooms: " << rooms.size() << "\n";
    outFile << "Time Slots Used: " << slotCourses.size() << "\n";
    outFile << "Conflicts Resolved: " << conflictGraph.size() << "\n";

    outFile.close();
    cout << "Timetable saved to timetable_output.txt" << endl;
}

// ==================== SFML COMPONENTS ====================

class TextBox {
public:
    sf::RectangleShape box;
    sf::Text text;
    sf::Text label;
    string content;
    bool isActive;
    bool numbersOnly;

    TextBox(float x, float y, float width, float height, const string& labelText, const sf::Font& font, bool numOnly = false) 
        : text(font), label(font), content(""), isActive(false), numbersOnly(numOnly) {
        
        box.setPosition({x, y});
        box.setSize({width, height});
        box.setFillColor(sf::Color(50, 50, 60));
        box.setOutlineThickness(2);
        box.setOutlineColor(sf::Color(100, 100, 120));
        
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::White);
        text.setPosition({x + 5, y + 10});
        
        label.setString(labelText);
        label.setCharacterSize(14);
        label.setFillColor(sf::Color(200, 200, 200));
        label.setPosition({x, y - 20});
    }

    void handleInput(sf::Event::TextEntered textEvent) {
        if (!isActive) return;
        
        char c = static_cast<char>(textEvent.unicode);
        
        if (c == 8 && !content.empty()) { // Backspace
            content.pop_back();
        } else if (c >= 32 && c < 127) {
            if (numbersOnly && (c < '0' || c > '9')) return;
            if (content.length() < 30) {
                content += c;
            }
        }
        
        text.setString(content);
    }

    bool isMouseOver(sf::Vector2i mousePos) {
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        return box.getGlobalBounds().contains(mousePosF);
    }

    void setActive(bool active) {
        isActive = active;
        box.setOutlineColor(isActive ? sf::Color::Yellow : sf::Color(100, 100, 120));
    }

    void draw(sf::RenderWindow& window) {
        window.draw(box);
        window.draw(label);
        window.draw(text);
    }

    string getContent() const { return content; }
    void clear() { content = ""; text.setString(""); }
};

class Button {
public:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color normalColor;
    sf::Color hoverColor;
    bool isHovered;

    Button(float x, float y, float width, float height, const string& label, const sf::Font& font) 
        : text(font) {
        
        text.setString(label);
        text.setCharacterSize(18);
        
        shape.setPosition({x, y});
        shape.setSize({width, height});
        normalColor = sf::Color(70, 130, 180);
        hoverColor = sf::Color(100, 149, 237);
        shape.setFillColor(normalColor);
        shape.setOutlineThickness(2);
        shape.setOutlineColor(sf::Color::White);

        text.setFillColor(sf::Color::White);

        sf::FloatRect textBounds = text.getLocalBounds();
        float textX = textBounds.position.x + textBounds.size.x / 2.0f;
        float textY = textBounds.position.y + textBounds.size.y / 2.0f;
        text.setOrigin({textX, textY});
        text.setPosition({x + width / 2.0f, y + height / 2.0f});

        isHovered = false;
    }

    bool isMouseOver(sf::Vector2i mousePos) {
        sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
        return shape.getGlobalBounds().contains(mousePosF);
    }

    void update(sf::Vector2i mousePos) {
        isHovered = isMouseOver(mousePos);
        shape.setFillColor(isHovered ? hoverColor : normalColor);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
        window.draw(text);
    }
};

// ==================== MAIN ====================

int main() {
    initializeDefaultTimeSlots();
    logActivity("SYSTEM", "Application started");

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(1400, 850)), "Intelligent Course Scheduling System");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        if (!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
            if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
                cerr << "Error loading font! Please ensure arial.ttf is in the same directory." << endl;
                return -1;
            }
        }
    }

    enum Screen { MENU, VIEW_STUDENTS, VIEW_COURSES, VIEW_ROOMS, VIEW_TIMETABLE, 
                  FILE_LOAD_OPTIONS, ANALYTICS, BST_SEARCH };
    Screen currentScreen = MENU;
    string statusMessage = "Welcome! Load CSV files to begin.";
    float scrollOffset = 0;

    // BST Search variables
    TextBox searchStudentBox(300, 200, 300, 40, "Enter Student ID:", font, true);
    TextBox searchCourseBox(700, 200, 300, 40, "Enter Course ID:", font, true);
    string searchResult = "";

    // Menu buttons
    vector<Button> menuButtons;
    menuButtons.push_back(Button(400, 120, 600, 55, "Load CSV Files", font));
    menuButtons.push_back(Button(400, 185, 600, 55, "View Students", font));
    menuButtons.push_back(Button(400, 250, 600, 55, "View Courses", font));
    menuButtons.push_back(Button(400, 315, 600, 55, "View Rooms", font));
    menuButtons.push_back(Button(400, 380, 600, 55, "BST Search (Student/Course)", font));
    menuButtons.push_back(Button(400, 445, 600, 55, "Generate Timetable", font));
    menuButtons.push_back(Button(400, 510, 600, 55, "View Timetable", font));
    menuButtons.push_back(Button(400, 575, 600, 55, "Analytics Report", font));
    menuButtons.push_back(Button(400, 640, 600, 55, "Exit", font));

    Button backButton(50, 770, 150, 50, "Back", font);

    vector<Button> fileLoadButtons;
    fileLoadButtons.push_back(Button(300, 250, 800, 80, "Load from Current Folder", font));
    fileLoadButtons.push_back(Button(300, 370, 800, 80, "Browse and Select Files", font));
    fileLoadButtons.push_back(Button(300, 490, 800, 80, "Back to Menu", font));

    Button searchStudentBtn(300, 260, 300, 40, "Search Student", font);
    Button searchCourseBtn(700, 260, 300, 40, "Search Course", font);

    while (window.isOpen()) {
        while (const optional<sf::Event> event = window.pollEvent()) {
            if (!event.has_value()) break;
            
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                if (currentScreen == BST_SEARCH) {
                    searchStudentBox.handleInput(*textEvent);
                    searchCourseBox.handleInput(*textEvent);
                }
            }

            if (const auto* scrollEvent = event->getIf<sf::Event::MouseWheelScrolled>()) {
                if (currentScreen != MENU && currentScreen != BST_SEARCH) {
                    scrollOffset += scrollEvent->delta * 20;
                    if (scrollOffset > 0) scrollOffset = 0;
                }
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);

                if (currentScreen == MENU) {
                    if (menuButtons[0].isMouseOver(mousePos)) {
                        currentScreen = FILE_LOAD_OPTIONS;
                        scrollOffset = 0;
                    }
                    else if (menuButtons[1].isMouseOver(mousePos)) {
                        currentScreen = VIEW_STUDENTS;
                        scrollOffset = 0;
                    }
                    else if (menuButtons[2].isMouseOver(mousePos)) {
                        currentScreen = VIEW_COURSES;
                        scrollOffset = 0;
                    }
                    else if (menuButtons[3].isMouseOver(mousePos)) {
                        currentScreen = VIEW_ROOMS;
                        scrollOffset = 0;
                    }
                    else if (menuButtons[4].isMouseOver(mousePos)) {
                        currentScreen = BST_SEARCH;
                        searchResult = "";
                        searchStudentBox.clear();
                        searchCourseBox.clear();
                    }
                    else if (menuButtons[5].isMouseOver(mousePos)) {
                        if (students.empty() || courses.empty() || rooms.empty()) {
                            statusMessage = "Error: Please load CSV files first!";
                        } else {
                            updateCourseEnrollments();
                            buildConflictGraph();
                            buildCourseGraph();
                            welshPowellColoring();
                            allocateRoomsWithHeap();
                            saveTimetableToFile();
                            statusMessage = "Timetable generated successfully!";
                            logActivity("GENERATE", "Timetable generated");
                        }
                    }
                    else if (menuButtons[6].isMouseOver(mousePos)) {
                        if (courseTimeSlot.empty()) {
                            statusMessage = "Please generate timetable first!";
                        } else {
                            currentScreen = VIEW_TIMETABLE;
                            scrollOffset = 0;
                        }
                    }
                    else if (menuButtons[7].isMouseOver(mousePos)) {
                        currentScreen = ANALYTICS;
                        scrollOffset = 0;
                    }
                    else if (menuButtons[8].isMouseOver(mousePos)) {
                        window.close();
                    }
                }
                else if (currentScreen == FILE_LOAD_OPTIONS) {
                    if (fileLoadButtons[0].isMouseOver(mousePos)) {
                        if (loadFromCurrentFolder()) {
                            statusMessage = "All CSV files loaded successfully!";
                            logActivity("FILE_LOAD", "Loaded from current folder");
                        } else {
                            statusMessage = "Error: Some CSV files not found.";
                        }
                        currentScreen = MENU;
                    }
                    else if (fileLoadButtons[1].isMouseOver(mousePos)) {
                        if (loadFromBrowse()) {
                            statusMessage = "All CSV files loaded successfully!";
                            logActivity("FILE_LOAD", "Loaded from browser");
                        } else {
                            statusMessage = "Error: File selection cancelled.";
                        }
                        currentScreen = MENU;
                    }
                    else if (fileLoadButtons[2].isMouseOver(mousePos)) {
                        currentScreen = MENU;
                        scrollOffset = 0;
                    }
                }
                else if (currentScreen == BST_SEARCH) {
                    if (searchStudentBox.isMouseOver(mousePos)) {
                        searchStudentBox.setActive(true);
                        searchCourseBox.setActive(false);
                    }
                    else if (searchCourseBox.isMouseOver(mousePos)) {
                        searchCourseBox.setActive(true);
                        searchStudentBox.setActive(false);
                    }
                    else if (searchStudentBtn.isMouseOver(mousePos)) {
                        string idStr = searchStudentBox.getContent();
                        if (!idStr.empty()) {
                            int id = stringToInt(idStr);
                            Student* student = studentBST.search(id);
                            
                            if (student) {
                                searchResult = "Student Found using BST!\n\n";
                                searchResult += "ID: " + intToString(student->id) + "\n";
                                searchResult += "Name: " + student->name + "\n";
                                searchResult += "Enrolled Courses: ";
                                for (size_t i = 0; i < student->courses.size(); i++) {
                                    if (i > 0) searchResult += ", ";
                                    searchResult += intToString(student->courses[i]);
                                }
                                logActivity("BST_SEARCH", "Found student ID " + intToString(id));
                            } else {
                                searchResult = "Student ID " + idStr + " not found in BST.";
                            }
                        }
                    }
                    else if (searchCourseBtn.isMouseOver(mousePos)) {
                        string idStr = searchCourseBox.getContent();
                        if (!idStr.empty()) {
                            int id = stringToInt(idStr);
                            Course* course = courseBST.search(id);
                            
                            if (course) {
                                searchResult = "Course Found using BST!\n\n";
                                searchResult += "ID: " + intToString(course->id) + "\n";
                                searchResult += "Name: " + course->name + "\n";
                                searchResult += "Expected Students: " + intToString(course->expectedStudents) + "\n";
                                searchResult += "Professor ID: " + intToString(course->professor) + "\n";
                                searchResult += "Enrolled: " + intToString(course->students.size()) + " students";
                                logActivity("BST_SEARCH", "Found course ID " + intToString(id));
                            } else {
                                searchResult = "Course ID " + idStr + " not found in BST.";
                            }
                        }
                    }
                    else if (backButton.isMouseOver(mousePos)) {
                        currentScreen = MENU;
                    }
                }
                else {
                    if (backButton.isMouseOver(mousePos)) {
                        currentScreen = MENU;
                        scrollOffset = 0;
                    }
                }
            }
        }

        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        if (currentScreen == MENU) {
            for (size_t i = 0; i < menuButtons.size(); i++) {
                menuButtons[i].update(mousePos);
            }
        } else if (currentScreen == FILE_LOAD_OPTIONS) {
            for (size_t i = 0; i < fileLoadButtons.size(); i++) {
                fileLoadButtons[i].update(mousePos);
            }
        } else if (currentScreen == BST_SEARCH) {
            searchStudentBtn.update(mousePos);
            searchCourseBtn.update(mousePos);
            backButton.update(mousePos);
        } else {
            backButton.update(mousePos);
        }

        window.clear(sf::Color(30, 30, 40));

        if (currentScreen == MENU) {
            sf::Text title(font);
            title.setString("INTELLIGENT COURSE SCHEDULING SYSTEM");
            title.setCharacterSize(36);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            sf::FloatRect titleBounds = title.getLocalBounds();
            title.setPosition(sf::Vector2f((1400 - titleBounds.size.x) / 2.0f, 30));
            window.draw(title);

            for (size_t i = 0; i < menuButtons.size(); i++) {
                menuButtons[i].draw(window);
            }

            sf::Text status(font);
            status.setString(statusMessage);
            status.setCharacterSize(16);
            status.setFillColor(sf::Color(150, 255, 150));
            sf::FloatRect statusBounds = status.getLocalBounds();
            status.setPosition(sf::Vector2f((1400 - statusBounds.size.x) / 2.0f, 730));
            window.draw(status);

            stringstream stats;
            stats << "Loaded: " << students.size() << " Students | "
                  << courses.size() << " Courses | "
                  << rooms.size() << " Rooms";
            sf::Text statsText(font);
            statsText.setString(stats.str());
            statsText.setCharacterSize(14);
            statsText.setFillColor(sf::Color(200, 200, 200));
            sf::FloatRect statsBounds = statsText.getLocalBounds();
            statsText.setPosition(sf::Vector2f((1400 - statsBounds.size.x) / 2.0f, 760));
            window.draw(statsText);

        } else if (currentScreen == BST_SEARCH) {
            sf::Text title(font);
            title.setString("BST SEARCH - Fast O(log n) Lookup");
            title.setCharacterSize(32);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            sf::FloatRect titleBounds = title.getLocalBounds();
            title.setPosition(sf::Vector2f((1400 - titleBounds.size.x) / 2.0f, 80));
            window.draw(title);

            sf::Text info(font);
            info.setString("Binary Search Tree provides logarithmic search time complexity");
            info.setCharacterSize(16);
            info.setFillColor(sf::Color(180, 180, 180));
            sf::FloatRect infoBounds = info.getLocalBounds();
            info.setPosition(sf::Vector2f((1400 - infoBounds.size.x) / 2.0f, 130));
            window.draw(info);

            searchStudentBox.draw(window);
            searchCourseBox.draw(window);
            searchStudentBtn.draw(window);
            searchCourseBtn.draw(window);

            if (!searchResult.empty()) {
                sf::Text resultTitle(font);
                resultTitle.setString("Search Result:");
                resultTitle.setCharacterSize(20);
                resultTitle.setFillColor(sf::Color(100, 255, 100));
                resultTitle.setStyle(sf::Text::Bold);
                resultTitle.setPosition(sf::Vector2f(350, 350));
                window.draw(resultTitle);

                sf::Text result(font);
                result.setString(searchResult);
                result.setCharacterSize(16);
                result.setFillColor(sf::Color::White);
                result.setPosition(sf::Vector2f(350, 390));
                window.draw(result);
            }

            backButton.draw(window);

        } else if (currentScreen == VIEW_STUDENTS) {
            float yPos = 20 + scrollOffset;

            sf::Text title(font);
            title.setString("STUDENTS (" + intToString(students.size()) + ")");
            title.setCharacterSize(28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(50, yPos));
            window.draw(title);
            yPos += 50;

            int count = 0;
            for (map<int, Student>::iterator it = students.begin(); it != students.end() && count < 30; it++, count++) {
                stringstream ss;
                ss << "ID: " << it->first << " | Name: " << it->second.name << " | Courses: ";
                for (size_t i = 0; i < it->second.courses.size(); i++) {
                    if (i > 0) ss << ", ";
                    ss << it->second.courses[i];
                }

                sf::Text line(font);
                line.setString(ss.str());
                line.setCharacterSize(14);
                line.setFillColor(sf::Color::White);
                line.setPosition(sf::Vector2f(70, yPos));
                window.draw(line);
                yPos += 25;
            }

            if (students.size() > 30) {
                sf::Text more(font);
                more.setString("... and " + intToString(students.size() - 30) + " more (scroll to see more)");
                more.setCharacterSize(14);
                more.setFillColor(sf::Color(150, 150, 150));
                more.setPosition(sf::Vector2f(70, yPos));
                window.draw(more);
            }

            backButton.draw(window);

        } else if (currentScreen == VIEW_COURSES) {
            float yPos = 20 + scrollOffset;

            sf::Text title(font);
            title.setString("COURSES (" + intToString(courses.size()) + ")");
            title.setCharacterSize(28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(50, yPos));
            window.draw(title);
            yPos += 50;

            int count = 0;
            for (map<int, Course>::iterator it = courses.begin(); it != courses.end() && count < 30; it++, count++) {
                stringstream ss;
                ss << "ID: " << it->first << " | " << it->second.name 
                   << " | Students: " << it->second.expectedStudents 
                   << " | Professor: " << it->second.professor;

                sf::Text line(font);
                line.setString(ss.str());
                line.setCharacterSize(14);
                line.setFillColor(sf::Color::White);
                line.setPosition(sf::Vector2f(70, yPos));
                window.draw(line);
                yPos += 25;
            }

            if (courses.size() > 30) {
                sf::Text more(font);
                more.setString("... and " + intToString(courses.size() - 30) + " more (scroll to see more)");
                more.setCharacterSize(14);
                more.setFillColor(sf::Color(150, 150, 150));
                more.setPosition(sf::Vector2f(70, yPos));
                window.draw(more);
            }

            backButton.draw(window);

        } else if (currentScreen == VIEW_ROOMS) {
            float yPos = 20 + scrollOffset;

            sf::Text title(font);
            title.setString("ROOMS (" + intToString(rooms.size()) + ")");
            title.setCharacterSize(28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(50, yPos));
            window.draw(title);
            yPos += 50;

            int count = 0;
            for (map<int, Room>::iterator it = rooms.begin(); it != rooms.end() && count < 50; it++, count++) {
                stringstream ss;
                ss << "ID: " << it->first << " | " << it->second.name
                   << " | Capacity: " << it->second.capacity;

                sf::Text line(font);
                line.setString(ss.str());
                line.setCharacterSize(14);
                line.setFillColor(sf::Color::White);
                line.setPosition(sf::Vector2f(70, yPos));
                window.draw(line);
                yPos += 25;
            }

            if (rooms.size() > 50) {
                sf::Text more(font);
                more.setString("... and " + intToString(rooms.size() - 50) + " more (scroll)");
                more.setCharacterSize(14);
                more.setFillColor(sf::Color(150, 150, 150));
                more.setPosition(sf::Vector2f(70, yPos));
                window.draw(more);
            }

            backButton.draw(window);

        } else if (currentScreen == VIEW_TIMETABLE) {
            float yPos = 20 + scrollOffset;

            sf::Text title(font);
            title.setString("GENERATED TIMETABLE");
            title.setCharacterSize(28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(50, yPos));
            window.draw(title);
            yPos += 50;

            map<int, vector<int>> slotCourses;
            for (map<int, int>::iterator it = courseTimeSlot.begin(); it != courseTimeSlot.end(); it++) {
                slotCourses[it->second].push_back(it->first);
            }

            for (map<int, vector<int>>::iterator it = slotCourses.begin(); it != slotCourses.end(); it++) {
                int slot = it->first;
                vector<int>& coursesAtSlot = it->second;

                sf::Text slotTitle(font);
                slotTitle.setString(timeSlots[slot].time);
                slotTitle.setCharacterSize(18);
                slotTitle.setFillColor(sf::Color(255, 200, 100));
                slotTitle.setStyle(sf::Text::Bold);
                slotTitle.setPosition(sf::Vector2f(50, yPos));
                window.draw(slotTitle);
                yPos += 30;

                for (size_t i = 0; i < coursesAtSlot.size(); i++) {
                    int cid = coursesAtSlot[i];
                    stringstream ss;
                    ss << "  Course " << cid << ": " << courses[cid].name;

                    if (courseRoom.find(cid) != courseRoom.end()) {
                        int rid = courseRoom[cid];
                        ss << " -> Room " << rooms[rid].name << " (Cap: " << rooms[rid].capacity << ")";
                    } else {
                        ss << " -> UNALLOCATED";
                    }

                    sf::Text line(font);
                    line.setString(ss.str());
                    line.setCharacterSize(13);
                    line.setFillColor(sf::Color::White);
                    line.setPosition(sf::Vector2f(70, yPos));
                    window.draw(line);
                    yPos += 22;
                }
                yPos += 10;
            }

            backButton.draw(window);

        } else if (currentScreen == FILE_LOAD_OPTIONS) {
            sf::Text title(font);
            title.setString("LOAD CSV FILES");
            title.setCharacterSize(32);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            sf::FloatRect titleBounds = title.getLocalBounds();
            title.setPosition(sf::Vector2f((1400 - titleBounds.size.x) / 2.0f, 100));
            window.draw(title);

            sf::Text instruction(font);
            instruction.setString("Choose how you want to load your CSV files:");
            instruction.setCharacterSize(18);
            instruction.setFillColor(sf::Color(200, 200, 200));
            sf::FloatRect instBounds = instruction.getLocalBounds();
            instruction.setPosition(sf::Vector2f((1400 - instBounds.size.x) / 2.0f, 170));
            window.draw(instruction);

            for (size_t i = 0; i < fileLoadButtons.size(); i++) {
                fileLoadButtons[i].draw(window);
            }

            sf::Text helpText(font);
            helpText.setString("Files needed: students.csv, courses.csv, rooms.csv, timeslots.csv");
            helpText.setCharacterSize(14);
            helpText.setFillColor(sf::Color(150, 150, 150));
            sf::FloatRect helpBounds = helpText.getLocalBounds();
            helpText.setPosition(sf::Vector2f((1400 - helpBounds.size.x) / 2.0f, 650));
            window.draw(helpText);

        } else if (currentScreen == ANALYTICS) {
            float yPos = 20 + scrollOffset;

            sf::Text title(font);
            title.setString("ANALYTICS REPORT");
            title.setCharacterSize(28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(50, yPos));
            window.draw(title);
            yPos += 50;

            stringstream report;
            report << "Total Students: " << students.size();
            sf::Text line1(font);
            line1.setString(report.str());
            line1.setCharacterSize(16);
            line1.setFillColor(sf::Color(100, 200, 255));
            line1.setPosition(sf::Vector2f(70, yPos));
            window.draw(line1);
            yPos += 30;

            stringstream report2;
            report2 << "Total Courses: " << courses.size();
            sf::Text line2(font);
            line2.setString(report2.str());
            line2.setCharacterSize(16);
            line2.setFillColor(sf::Color(100, 200, 255));
            line2.setPosition(sf::Vector2f(70, yPos));
            window.draw(line2);
            yPos += 30;

            stringstream report3;
            report3 << "Total Rooms: " << rooms.size();
            sf::Text line3(font);
            line3.setString(report3.str());
            line3.setCharacterSize(16);
            line3.setFillColor(sf::Color(100, 200, 255));
            line3.setPosition(sf::Vector2f(70, yPos));
            window.draw(line3);
            yPos += 50;

            int maxEnrolled = 0, maxCourseId = -1;
            for (map<int, Course>::iterator it = courses.begin(); it != courses.end(); it++) {
                if ((int)it->second.students.size() > maxEnrolled) {
                    maxEnrolled = it->second.students.size();
                    maxCourseId = it->first;
                }
            }

            if (maxCourseId != -1) {
                stringstream report4;
                report4 << "Most Enrolled Course: " << courses[maxCourseId].name << " (" << maxEnrolled << " students)";
                sf::Text line4(font);
                line4.setString(report4.str());
                line4.setCharacterSize(16);
                line4.setFillColor(sf::Color(150, 255, 150));
                line4.setPosition(sf::Vector2f(70, yPos));
                window.draw(line4);
                yPos += 30;
            }

            int maxCapacity = 0, maxRoomId = -1;
            for (map<int, Room>::iterator it = rooms.begin(); it != rooms.end(); it++) {
                if (it->second.capacity > maxCapacity) {
                    maxCapacity = it->second.capacity;
                    maxRoomId = it->first;
                }
            }

            if (maxRoomId != -1) {
                stringstream report5;
                report5 << "Largest Room: " << rooms[maxRoomId].name << " (Capacity: " << maxCapacity << ")";
                sf::Text line5(font);
                line5.setString(report5.str());
                line5.setCharacterSize(16);
                line5.setFillColor(sf::Color(150, 255, 150));
                line5.setPosition(sf::Vector2f(70, yPos));
                window.draw(line5);
                yPos += 30;
            }

            yPos += 20;
            sf::Text logTitle(font);
            logTitle.setString("ACTIVITY LOG (Last 10 actions):");
            logTitle.setCharacterSize(16);
            logTitle.setFillColor(sf::Color(200, 200, 100));
            logTitle.setStyle(sf::Text::Bold);
            logTitle.setPosition(sf::Vector2f(70, yPos));
            window.draw(logTitle);
            yPos += 30;

            vector<ActivityLog> logs = activityLog.getAllData();
            int startIdx = max(0, (int)logs.size() - 10);
            for (int i = startIdx; i < (int)logs.size(); i++) {
                sf::Text logLine(font);
                logLine.setString(logs[i].toString());
                logLine.setCharacterSize(13);
                logLine.setFillColor(sf::Color(180, 180, 180));
                logLine.setPosition(sf::Vector2f(70, yPos));
                window.draw(logLine);
                yPos += 20;
            }

            backButton.draw(window);
        }

        window.display();
    }

    logActivity("SYSTEM", "Application closed");
    return 0;
}
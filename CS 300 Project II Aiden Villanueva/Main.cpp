/*
* ABCU Course Information Catalogue App
* This program allows users to view course information for ABCU,
* including prerequisites.
*
* SNHU CS 300 - DSA: Analysis and Design
* Author: Aiden Villanueva
* Date: Aug. 12, 2025
* Version: 1.0
* License: MIT License
*/

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

// 'Course' object definition
struct Course {
	Course* left = nullptr;			// Pointer to left child in BST
	Course* right = nullptr;		// Pointer to right child in BST
	string name;					// Course name
	string description;				// Course description
	vector<string> prerequisites;	// Vector to hold prerequisites

	// Constructor to initialize a Course object
	Course(const string& n, const string& d, const vector<string>& p)
		: name(n), description(d), prerequisites(p) {
		// Initialize left and right pointers to nullptr
		left = nullptr;
		right = nullptr;
	}

	// Function to display course information
	void display() const {
		cout << "--------------------------------" << endl;
		cout << "Course Name: " << name << endl;
		cout << "Description: " << description << endl;
		cout << "Prerequisites: ";
		if (prerequisites.empty()) {
			cout << "None" << endl;
		}
		else {
			for (const auto& prereq : prerequisites) {
				cout << prereq << "\n";
			}
		}
		cout << "--------------------------------" << endl;
	}
};

// Private Binary Search Tree (BST) class to store Course objects
class CourseCatalogue {
private:
	Course* root; // Root of the BST
	// Recursive function to insert a course into the BST
	void insert(Course*& node, const Course& course) {
		if (node == nullptr) {
			node = new Course(course.name, course.description, course.prerequisites);
		}
		else if (course.name < node->name) {
			insert(node->left, course);
		}
		else if (course.name > node->name) {
			insert(node->right, course);
		}
		else {
			cout << "Course " << course.name << " already exists in the catalogue." << endl;
		}
	}

	// In-order traversal to print courses in alphabetical order
	void in_order_traversal(Course* node) const {
		if (node != nullptr) {
			in_order_traversal(node->left);
			node->display();
			in_order_traversal(node->right);
		}
	};

	// Recursive function to find a course by name
	Course* find(Course* node, const string& course_name) const {
		if (node == nullptr || node->name == course_name) {
			return node;
		}
		if (course_name < node->name) {
			return find(node->left, course_name);
		}
		return find(node->right, course_name);
	}
public:
	// Constructor to initialize the BST
	CourseCatalogue() : root(nullptr) {}
	void insert(const Course& course) {
		insert(root, course);
	}

	// Public function to print courses in alphabetical order
	void print_in_order() const {
		in_order_traversal(root);
	}

	// Public function to find a course by name
	Course* find(const string& course_name) const {
		return find(root, course_name);
	}

	// Public function to check if the BST is empty
	bool is_empty() const {
		return root == nullptr;
	}

	// Helper function to clear the BST recursively
	void clear(Course* node) {
		if (node != nullptr) {
			clear(node->left);
			clear(node->right);
			delete node;
		}
	}

	// Default destructor to clear the BST
	~CourseCatalogue() {
		clear(root); // Clear the BST when the CourseCatalogue is destroyed
		root = nullptr; // Set root to nullptr to avoid dangling pointer
	}
};

// Function prototypes
bool show_menu(CourseCatalogue& course_tree);
void load_course_list(const string& filename, CourseCatalogue& course_tree);
void find_course(const string& course_name, CourseCatalogue& course_tree);
void print_all_courses(CourseCatalogue& course_tree);

// Main function
int main() {
	// Initialize a new CourseBST object
	CourseCatalogue course_tree;

	// A welcome message
	cout << "Welcome to the ABCU Course Information App!" << endl;
	cout << "This app provides information about courses and their prerequisites." << endl;

	// Main running loop
	while (show_menu(course_tree)) {
		// Continue showing the menu until the user chooses to exit
	}

	cout << "Thank you for using the ABCU Course Information App!" << endl;
	return 0;
}

// A helper function to display the menu and handle user input
bool show_menu(CourseCatalogue& course_tree) {
	// Display the menu options
	cout << "\n----------------------------------------" << endl;
	cout << "Please select an option:" << endl;
	cout << "1. Load Courses from File" << endl;
	cout << "2. Print List of All Courses" << endl;
	cout << "3. Find a Course" << endl;
	cout << "9. Exit" << endl;
	cout << "---------------------------------------- \n" << endl;

	// Local variables to hold user input
	int choice;
	string filename = "CS 300 ABCU_Advising_Program_Input.csv"; // Default filename
	string course_name;

	// Get user input for menu choice
	cin >> choice;

	// Process the user's choice
	switch (choice) {
	case 1:
		cout << "Specify a file.csv or press enter for default. \n" << endl;
		cin.ignore(); // Clear the newline character from the input buffer
		getline(cin, filename); // Read the filename from user input
		if (filename.empty()) {
			filename = "CS 300 ABCU_Advising_Program_Input.csv"; // Reset to default if empty
		}
		load_course_list(filename, course_tree);
		return true; // Return true to continue the loop
	case 2:
		cout << "Printing all courses: " << endl;
		print_all_courses(course_tree);
		return true; // Return true to continue the loop
	case 3:
		cout << "Enter the course name to find: " << endl;
		cin >> course_name;
		find_course(course_name, course_tree);
		return true; // Return true to continue the loop
	case 9:
		cout << "Exiting the app. Goodbye!" << endl;
		return false; // Exit the loop and terminate the program
	default:
		cout << "Invalid choice. Please try again. \n" << endl;
		show_menu(course_tree);
		return true; // Return true to continue the loop
	}
}

// A helper function to load the course list from a comma separated values (csv) file
void load_course_list(const string& filename, CourseCatalogue& course_tree) {
	cout << "Loading courses from " << filename << "..." << endl;
	// A simple csv parser which loads the course data from the file into a BST via Course objects
	ifstream file(filename);
	if (!file.is_open()) {
		cout << "Error: Could not open file " << filename << endl;
		return;
	}
	// Read each line of the file and parse it into Course objects
	string line;
	while (getline(file, line)) {
		// Skip empty lines
		size_t pos1 = line.find(',');
		size_t pos2 = line.find(',', pos1 + 1);

		// Check if the line has the correct format
		if (pos1 == string::npos || pos2 == string::npos) {
			cout << "Error: Invalid line format in file. \n" << endl;
			continue;
		}

		// Extract course name, description, and prerequisites
		string name = line.substr(0, pos1);
		string description = line.substr(pos1 + 1, pos2 - pos1 - 1);
		vector<string> prerequisites;
		string prereq_str = line.substr(pos2 + 1);
		// Split prerequisites by comma
		stringstream ss(prereq_str);
		string prereq;
		while (getline(ss, prereq, ',')) {
			if (!prereq.empty()) {
				prerequisites.push_back(prereq);
			}
		}
		// Create a Course object with the parsed data
		Course course(name, description, prerequisites);

		// Insert the course into the BST
		course_tree.insert(course);
	}
}

// A helper function to find a course by name
void find_course(const string& course_name, CourseCatalogue& course_tree) {
	cout << "Searching for course: " << course_name << endl;
	Course* course = course_tree.find(course_name);
	if (course) {
		cout << "\n Course found! \n" << endl;
		course->display();
	}
	else {
		cout << "Course not found. \n" << endl;
	}
}

// A helper function to print all courses
void print_all_courses(CourseCatalogue& course_tree) {
	if (course_tree.is_empty()) {
		cout << "No courses available. \n" << endl;
		return;
	}
	cout << "----------------------------------------" << endl;
	course_tree.print_in_order();
	cout << "----------------------------------------" << endl;
	cout << "All courses printed successfully. \n" << endl;
}
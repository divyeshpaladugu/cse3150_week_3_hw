#include <iostream>
#include <cstring>   // for strlen, strcpy
#include <vector>

// TODO: function prototypes
void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity);
void updateGPA(double* gpaPtr, double newGpa);
void printStudent(const char* name, const double& gpa);
double averageGPA(const double gpas[], int size);

// TODO: implement addStudent
void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity) {
    if (size >= capacity) {
        throw "Error: list is full, cannot add more students.";
    }
    std::size_t n = std::strlen(name);
    char* stored = new char[n + 1];
    std::strcpy(stored, name);
    names[size] = stored;
    gpas[size] = gpa;
    size++;
}

// TODO: implement updateGPA
void updateGPA(double* gpaPtr, double newGpa) {
    if (gpaPtr != nullptr) {
        *gpaPtr = newGpa;
    }
}

// TODO: implement printStudent
void printStudent(const char* name, const double& gpa) {
    std::cout << "Name: " << name << ", GPA: " << gpa << std::endl;
}

// TODO: implement averageGPA
double averageGPA(const double gpas[], int size) {
    if (size == 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        sum += gpas[i];
    }
    return sum / static_cast<double>(size);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./program <capacity>" << std::endl;
        return 1;
    }

    int capacity = std::stoi(argv[1]);
    std::vector<char*> names(capacity);
    std::vector<double> gpas(capacity);

    int size = 0;

    int choice;
    do {
        std::cout << "Menu:\n";
        std::cout << "1. Add student\n";
        std::cout << "2. Update GPA\n";
        std::cout << "3. Print all students\n";
        std::cout << "4. Compute average GPA\n";
        std::cout << "5. Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                // Add student
                char tempName[256];
                std::cout << "Enter student name: ";
                std::cin.width(256);
                std::cin >> tempName;

                double gpa;
                std::cout << "Enter GPA: ";
                std::cin >> gpa;

                try {
                    addStudent(tempName, gpa, names.data(), gpas.data(), size, capacity);
                    std::cout << "Student added." << std::endl;
                } catch (const char* /*msg*/) {
                    std::cout << "List full" << std::endl;
                }
                break;
            }
            case 2: {
                // Update GPA
                if (size == 0) {
                    std::cout << "No students to update." << std::endl;
                    break;
                }

                int idx;
                std::cout << "Enter index to update (0.." << (size - 1) << "): ";
                std::cin >> idx;

                if (idx < 0 || idx >= size) {
                    std::cout << "Invalid index" << std::endl;
                    break;
                }

                double newGpa;
                std::cout << "Enter new GPA: ";
                std::cin >> newGpa;

                updateGPA(&gpas[idx], newGpa);
                std::cout << "GPA updated for " << names[idx] << "." << std::endl;
                break;
            }
            case 3: {
                // Print all students
                if (size == 0) {
                    std::cout << "No students." << std::endl;
                } else {
                    for (int i = 0; i < size; ++i) {
                        printStudent(names[i], gpas[i]);
                    }
                }
                break;
            }
            case 4: {
                // Compute average GPA
                if (size == 0) {
                    std::cout << "No students" << std::endl;
                } else {
                    try {
                        double avg = averageGPA(gpas.data(), size);
                        std::cout << "Average GPA: " << avg << std::endl;
                    } catch (const char* msg) {
                        std::cout << msg << std::endl;
                    }
                }
                break;
            }
            case 5: {
                std::cout << "Goodbye!" << std::endl;
                break;
            }
            default: {
                std::cout << "Invalid choice" << std::endl;
            }
        }
    } while (choice != 5);

    // TODO: free memory
    for (int i = 0; i < size; ++i) {
        delete[] names[i];
        names[i] = nullptr;
    }
    return 0;
}

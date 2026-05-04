#include "MyContainer.h"
#include "Developer.h"
#include "Manager.h"
#include "Tester.h"
#include "PendingQueue.h"
#include <iostream>
#include <algorithm>
#include <string>

void printMessage(const std::string& msg) {
    std::cout << "[FUNCTION] " << msg << std::endl;
}

void printEmployeeInfo(Employee* emp) {
    std::cout << "[METHOD CALL] ";
    emp->displayInfo();
    std::cout << std::endl;
}

void addEmployeeToContainer(MyContainer<Employee*>& container, Employee* emp) {
    container.push_back(emp);
    std::cout << "[ADDED] Employee ID " << emp->getId() << " added to container" << std::endl;
}

void printAllEmployees(const MyContainer<Employee*>& container) {
    std::cout << "\n=== All Employees (sorted by ID automatically) ===" << std::endl;
    for (auto it = container.begin(); it != container.end(); ++it) {
        (*it)->displayInfo();
        std::cout << std::endl;
    }
}

void findAndDisplayEmployee(MyContainer<Employee*>& container, int id) {
    auto it = std::find_if(container.begin(), container.end(), 
        [id](Employee* emp) { return emp->getId() == id; });
    
    if (it != container.end()) {
        std::cout << "\nFound employee with ID " << id << ": ";
        (*it)->displayInfo();
        std::cout << std::endl;
    } else {
        std::cout << "\nEmployee with ID " << id << " not found" << std::endl;
    }
}

void demonstrateHighEfficiencyEmployees(const MyContainer<Employee*>& container) {
    std::cout << "\n=== High Efficiency Employees (Efficiency > 0.85) ===" << std::endl;
    
    for (auto it = container.begin(); it != container.end(); ++it) {
        double efficiency = (*it)->getEfficiency();
        if (efficiency > 0.85) {
            (*it)->displayInfo();
            std::cout << " - Efficiency: " << (efficiency * 100) << "%" << std::endl;
        }
    }
}

int main() {
    std::cout << "=== Demonstration of PendingQueue with IT-Company ===" << std::endl;
    
    PendingQueue queue;
    MyContainer<Employee*> company;
    
    Developer* dev1 = new Developer("Alice", 105, 75000, "C++", 450);
    Developer* dev2 = new Developer("Diana", 101, 80000, "Python", 600);
    Manager* mgr1 = new Manager("Bob", 104, 90000, 8, 5);
    Manager* mgr2 = new Manager("Eve", 102, 95000, 12, 7);
    Tester* tst1 = new Tester("Charlie", 106, 65000, 25, "Selenium");
    Tester* tst2 = new Tester("Frank", 103, 70000, 30, "Cypress");
    
    std::cout << "\n--- Enqueuing operations ---" << std::endl;
    
    queue.enqueue(printMessage, "Starting to add employees");
    
    queue.enqueue(addEmployeeToContainer, std::ref(company), dev1);
    queue.enqueue(addEmployeeToContainer, std::ref(company), dev2);
    queue.enqueue(addEmployeeToContainer, std::ref(company), mgr1);
    queue.enqueue(addEmployeeToContainer, std::ref(company), mgr2);
    queue.enqueue(addEmployeeToContainer, std::ref(company), tst1);
    queue.enqueue(addEmployeeToContainer, std::ref(company), tst2);
    
    queue.enqueue(printMessage, "All employees added, now printing");
    
    queue.enqueue([&company]() {
        printAllEmployees(company);
    });
    
    queue.enqueue([&company]() {
        findAndDisplayEmployee(company, 103);
    });
    
    queue.enqueue([&company]() {
        demonstrateHighEfficiencyEmployees(company);
    });
    
    queue.enqueue([&company]() {
        std::cout << "\n=== Work demonstration ===" << std::endl;
        for (const auto& emp : company) {
            emp->work();
        }
    });
    
    queue.enqueue(printMessage, "All operations completed!");
    
    std::cout << "\n--- Enqueued " << queue.pending_count() << " pending calls ---" << std::endl;
    
    std::cout << "\n--- Running all pending calls one by one ---" << std::endl;
    queue.run_all();
    
    std::cout << "\n--- Testing method call with member function ---" << std::endl;
    PendingQueue methodQueue;
    
    methodQueue.enqueue(&Employee::displayInfo, dev1);
    methodQueue.enqueue(&Employee::displayInfo, mgr1);
    methodQueue.enqueue(&Employee::displayInfo, tst1);
    
    std::cout << "Running method calls:" << std::endl;
    methodQueue.run_all();
    
    delete dev1;
    delete dev2;
    delete mgr1;
    delete mgr2;
    delete tst1;
    delete tst2;
    
    std::cout << "\n=== Program finished ===" << std::endl;
    
    return 0;
}
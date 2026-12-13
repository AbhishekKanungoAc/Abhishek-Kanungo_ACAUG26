 
import java.io.*;
import java.util.*;

// Parent class
class Employee {
    int id;
    String name;
    double salary;

    Employee(int id, String name, double salary) {
        this.id = id;
        this.name = name;
        this.salary = salary;
    }

    void display() {
        System.out.println("ID: " + id);
        System.out.println("Name: " + name);
        System.out.println("Salary: " + salary);
    }

    String getName() {
        return name;
    }
}

// Child class
class Manager extends Employee {
    String department;

    Manager(int id, String name, double salary, String department) {
        super(id, name, salary);
        this.department = department;
    }

    @Override
    void display() {
        System.out.println("\n--- Manager ---");
        super.display();
        System.out.println("Department: " + department);
    }
}

// Child class
class Engineer extends Employee {
    String technology;

    Engineer(int id, String name, double salary, String technology) {
        super(id, name, salary);
        this.technology = technology;
    }

    @Override
    void display() {
        System.out.println("\n--- Engineer ---");
        super.display();
        System.out.println("Technology: " + technology);
    }
}

// Child class
class SalesPerson extends Employee {
    double sales;

    SalesPerson(int id, String name, double salary, double sales) {
        super(id, name, salary);
        this.sales = sales;
    }

    @Override
    void display() {
        System.out.println("\n--- Sales Person ---");
        super.display();
        System.out.println("Sales: " + sales);
    }
}

// Main class
public class EmployeeAssignment {

    static Employee[] employees = new Employee[100];
    static int count = 0;
    static int currentIndex = 0;

    static Scanner sc = new Scanner(System.in);

    public static void main(String[] args) {

        int choice;

        do {
            System.out.println("\n===== EMPLOYEE MANAGEMENT SYSTEM =====");
            System.out.println("1. Add an Employee");
            System.out.println("2. Display");
            System.out.println("3. Sort");
            System.out.println("4. Save to File");
            System.out.println("5. Load from File");
            System.out.println("6. Exit");
            System.out.print("Enter choice: ");

            choice = sc.nextInt();

            switch (choice) {

                case 1:
                    addMenu();
                    break;

                case 2:
                    displayMenu();
                    break;

                case 3:
                    sortMenu();
                    break;

                case 4:
                    saveToFile();
                    break;

                case 5:
                    loadFromFile();
                    break;

                case 6:
                    System.out.println("Program exited.");
                    break;

                default:
                    System.out.println("Invalid choice.");
            }

        } while (choice != 6);
    }

    // ================= ADD MENU =================

    static void addMenu() {

        char choice;

        do {
            System.out.println("\n--- Add an Employee ---");
            System.out.println("a. Manager");
            System.out.println("b. Engineer");
            System.out.println("c. Sales Person");
            System.out.println("d. Exit to Main Menu");
            System.out.print("Enter choice: ");

            choice = sc.next().charAt(0);

            switch (choice) {

                case 'a':
                    addManager();
                    break;

                case 'b':
                    addEngineer();
                    break;

                case 'c':
                    addSalesPerson();
                    break;

                case 'd':
                    break;

                default:
                    System.out.println("Invalid choice.");
            }

        } while (choice != 'd');
    }

    static void addManager() {

        System.out.print("Enter ID: ");
        int id = sc.nextInt();

        System.out.print("Enter Name: ");
        String name = sc.next();

        System.out.print("Enter Salary: ");
        double salary = sc.nextDouble();

        System.out.print("Enter Department: ");
        String department = sc.next();

        employees[count] = new Manager(id, name, salary, department);
        count++;

        System.out.println("Manager added successfully.");
    }

    static void addEngineer() {

        System.out.print("Enter ID: ");
        int id = sc.nextInt();

        System.out.print("Enter Name: ");
        String name = sc.next();

        System.out.print("Enter Salary: ");
        double salary = sc.nextDouble();

        System.out.print("Enter Technology: ");
        String technology = sc.next();

        employees[count] = new Engineer(id, name, salary, technology);
        count++;

        System.out.println("Engineer added successfully.");
    }

    static void addSalesPerson() {

        System.out.print("Enter ID: ");
        int id = sc.nextInt();

        System.out.print("Enter Name: ");
        String name = sc.next();

        System.out.print("Enter Salary: ");
        double salary = sc.nextDouble();

        System.out.print("Enter Sales: ");
        double sales = sc.nextDouble();

        employees[count] = new SalesPerson(id, name, salary, sales);
        count++;

        System.out.println("Sales Person added successfully.");
    }

    // ================= DISPLAY MENU =================

    static void displayMenu() {

        char choice;

        do {
            System.out.println("\n--- Display ---");
            System.out.println("a. All Employees");
            System.out.println("b. First Employee");
            System.out.println("c. Next Employee");
            System.out.println("d. Previous Employee");
            System.out.println("e. Last Employee");
            System.out.println("f. Exit to Main Menu");
            System.out.print("Enter choice: ");

            choice = sc.next().charAt(0);

            switch (choice) {

                case 'a':
                    displayAll();
                    break;

                case 'b':
                    displayFirst();
                    break;

                case 'c':
                    displayNext();
                    break;

                case 'd':
                    displayPrevious();
                    break;

                case 'e':
                    displayLast();
                    break;

                case 'f':
                    break;

                default:
                    System.out.println("Invalid choice.");
            }

        } while (choice != 'f');
    }

    static void displayAll() {

        if (count == 0) {
            System.out.println("No employees available.");
            return;
        }

        for (int i = 0; i < count; i++) {
            employees[i].display();
        }
    }

    static void displayFirst() {

        if (count == 0) {
            System.out.println("No employees available.");
            return;
        }

        currentIndex = 0;
        employees[currentIndex].display();
    }

    static void displayNext() {

        if (count == 0) {
            System.out.println("No employees available.");
            return;
        }

        if (currentIndex < count - 1) {
            currentIndex++;
            employees[currentIndex].display();
        } else {
            System.out.println("Already at last employee.");
        }
    }

    static void displayPrevious() {

        if (count == 0) {
            System.out.println("No employees available.");
            return;
        }

        if (currentIndex > 0) {
            currentIndex--;
            employees[currentIndex].display();
        } else {
            System.out.println("Already at first employee.");
        }
    }

    static void displayLast() {

        if (count == 0) {
            System.out.println("No employees available.");
            return;
        }

        currentIndex = count - 1;
        employees[currentIndex].display();
    }

    // ================= SORT MENU =================

    static void sortMenu() {

        char choice;

        do {
            System.out.println("\n--- Sort ---");
            System.out.println("a. All Managers");
            System.out.println("b. All Engineers");
            System.out.println("c. All Sales Person");
            System.out.println("d. All Employees Alphabetic Ascending");
            System.out.println("e. All Employees Alphabetic Descending");
            System.out.println("f. Exit to Main Menu");
            System.out.print("Enter choice: ");

            choice = sc.next().charAt(0);

            switch (choice) {

                case 'a':
                    displayManagers();
                    break;

                case 'b':
                    displayEngineers();
                    break;

                case 'c':
                    displaySalesPersons();
                    break;

                case 'd':
                    sortAscending();
                    break;

                case 'e':
                    sortDescending();
                    break;

                case 'f':
                    break;

                default:
                    System.out.println("Invalid choice.");
            }

        } while (choice != 'f');
    }

    static void displayManagers() {

        for (int i = 0; i < count; i++) {

            if (employees[i] instanceof Manager) {
                employees[i].display();
            }
        }
    }

    static void displayEngineers() {

        for (int i = 0; i < count; i++) {

            if (employees[i] instanceof Engineer) {
                employees[i].display();
            }
        }
    }

    static void displaySalesPersons() {

        for (int i = 0; i < count; i++) {

            if (employees[i] instanceof SalesPerson) {
                employees[i].display();
            }
        }
    }

    static void sortAscending() {

        for (int i = 0; i < count - 1; i++) {

            for (int j = i + 1; j < count; j++) {

                if (employees[i].getName()
                        .compareToIgnoreCase(employees[j].getName()) > 0) {

                    Employee temp = employees[i];
                    employees[i] = employees[j];
                    employees[j] = temp;
                }
            }
        }

        System.out.println("Employees sorted A to Z.");
        displayAll();
    }

    static void sortDescending() {

        for (int i = 0; i < count - 1; i++) {

            for (int j = i + 1; j < count; j++) {

                if (employees[i].getName()
                        .compareToIgnoreCase(employees[j].getName()) < 0) {

                    Employee temp = employees[i];
                    employees[i] = employees[j];
                    employees[j] = temp;
                }
            }
        }

        System.out.println("Employees sorted Z to A.");
        displayAll();
    }

    // ================= SAVE TO FILE =================

    static void saveToFile() {

        try {

            FileWriter fw = new FileWriter("employees.txt");
            BufferedWriter bw = new BufferedWriter(fw);

            for (int i = 0; i < count; i++) {

                Employee e = employees[i];

                if (e instanceof Manager) {

                    Manager m = (Manager) e;

                    bw.write("Manager," + m.id + "," + m.name + ","
                            + m.salary + "," + m.department);

                } else if (e instanceof Engineer) {

                    Engineer eng = (Engineer) e;

                    bw.write("Engineer," + eng.id + "," + eng.name + ","
                            + eng.salary + "," + eng.technology);

                } else if (e instanceof SalesPerson) {

                    SalesPerson s = (SalesPerson) e;

                    bw.write("SalesPerson," + s.id + "," + s.name + ","
                            + s.salary + "," + s.sales);
                }

                bw.newLine();
            }

            bw.close();

            System.out.println("Employees saved successfully.");

        } catch (IOException e) {

            System.out.println("Error while saving file.");
        }
    }

    // ================= LOAD FROM FILE =================

    static void loadFromFile() {

        try {

            BufferedReader br =
                    new BufferedReader(new FileReader("employees.txt"));

            String line;

            count = 0;

            while ((line = br.readLine()) != null) {

                String[] data = line.split(",");

                String type = data[0];

                int id = Integer.parseInt(data[1]);
                String name = data[2];
                double salary = Double.parseDouble(data[3]);

                if (type.equals("Manager")) {

                    String department = data[4];

                    employees[count] =
                            new Manager(id, name, salary, department);

                } else if (type.equals("Engineer")) {

                    String technology = data[4];

                    employees[count] =
                            new Engineer(id, name, salary, technology);

                } else if (type.equals("SalesPerson")) {

                    double sales = Double.parseDouble(data[4]);

                    employees[count] =
                            new SalesPerson(id, name, salary, sales);
                }

                count++;
            }

            br.close();

            System.out.println("Employees loaded successfully.");

        } catch (IOException e) {

            System.out.println("File not found.");
        }
    }
}


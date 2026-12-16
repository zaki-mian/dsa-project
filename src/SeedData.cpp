#include "../include/SeedData.h"

namespace SeedData {

void loadStudents(StudentList& list) {
    list.clear();
    // 36 realistic student records from four intake cohorts (2021-2024), unsorted arrival order.
    // Includes intentional CGPA ties (3.72, 3.45, 3.18, 2.90, 3.60) to test sort stability.
    const Student initial[] = {
        {231042, "Ayesha Siddiqui",     3.72},
        {221083, "Bilal Mehmood",       3.18},
        {241085, "Hamza Farooq",        3.45},
        {231048, "Zainab Tariq",        3.89},
        {211044, "Usman Ghani",         2.74},
        {241082, "Maryam Nawaz",        3.72},
        {211041, "Saad Abdullah",       2.90},
        {231045, "Fatima Zahra",        3.60},
        {241088, "Danish Munir",        3.22},
        {221086, "Hira Qureshi",        3.45},
        {211047, "Taha Javed",          3.05},
        {231041, "Noor ul Ain",         3.94},
        {241084, "Omer Shehzad",        2.58},
        {221089, "Khadija Malik",       3.60},
        {231049, "Salman Haider",       3.18},
        {211042, "Rabia Basri",         3.33},
        {241089, "Hassan Raza",         2.90},
        {221082, "Amna Ilyas",          3.81},
        {231044, "Faisal Kareem",       2.67},
        {241090, "Sana Mir",            3.45},
        {211045, "Waleed Akram",        3.12},
        {231046, "Mahnoor Shah",        3.72},
        {221085, "Zohaib Anwar",        2.44},
        {241083, "Areeba Khan",         3.54},
        {211049, "Junaid Jamshed",      2.98},
        {231043, "Laiba Chaudhry",      3.66},
        {221088, "Mubashir Ali",        3.18},
        {241086, "Nimra Bukhari",       3.27},
        {211043, "Sikandar Hayat",      3.41},
        {231047, "Rimsha Aslam",        3.60},
        {221090, "Shahzaib Bhatti",     2.81},
        {241087, "Tooba Rehman",        3.49},
        {211046, "Umer Mukhtar",        3.08},
        {221084, "Wajiha Kazmi",        3.85},
        {211048, "Yasir Arafat",        2.90},
        {221087, "Zarish Iqbal",        3.39}
    };

    const int total = static_cast<int>(sizeof(initial) / sizeof(initial[0]));
    for (int i = 0; i < total; ++i) {
        list.insert(initial[i]);
    }
}

void syncHashTables(const StudentList& list,
                    ChainingHashTable& chainHT,
                    OpenAddressingHashTable& linearHT,
                    OpenAddressingHashTable& doubleHT) {
    chainHT.clear();
    linearHT.clear();
    doubleHT.clear();

    Student* arr = nullptr;
    int n = 0;
    list.exportArray(arr, n);
    for (int i = 0; i < n; ++i) {
        chainHT.insert(arr[i]);
        linearHT.insert(arr[i]);
        doubleHT.insert(arr[i]);
    }
    delete[] arr;
}

void loadServiceTickets(ServiceDesk& desk, const StudentList& list) {
    struct SeedReq {
        int sid;
        const char* cat;
        const char* note;
    };
    const SeedReq reqs[] = {
        {231042, "Transcript",   "Official seal copy needed for summer internship"},
        {221083, "Fee Voucher",  "Installment split request for Fall tuition"},
        {241085, "ID Card",      "Replacement smart card after hostel move-in"},
        {231048, "Course Add",   "Prerequisite waiver check for CS-405"}
    };
    for (int i = 0; i < 4; ++i) {
        Student found;
        std::string sname = "Unregistered";
        if (list.findById(reqs[i].sid, found)) sname = found.name;
        desk.submit(reqs[i].sid, sname, reqs[i].cat, reqs[i].note);
    }
}

void loadCourses(CourseBST& bst, AcademicHierarchy& hierarchy) {
    bst.clear();
    // Inserted in balanced order so root is CS-301 and subtrees have depth 4
    const Course catalog[] = {
        {"CS-301", "Operating Systems",              3, "Computer Science",       "BS Computer Science"},
        {"CS-201", "Data Structures & Algorithms",   4, "Computer Science",       "BS Computer Science"},
        {"EE-205", "Signals and Systems",            3, "Electrical Engineering", "BS Electrical Engineering"},
        {"AI-210", "Foundations of Machine Learning",3, "Computer Science",       "BS Artificial Intelligence"},
        {"CS-215", "Database Systems",               3, "Computer Science",       "BS Computer Science"},
        {"CS-405", "Computer Networks",              3, "Computer Science",       "BS Computer Science"},
        {"MG-220", "Operations Management",          3, "Management Sciences",    "BBA"},
        {"AI-105", "Linear Algebra for AI",          3, "Computer Science",       "BS Artificial Intelligence"},
        {"AI-312", "Computer Vision",                3, "Computer Science",       "BS Artificial Intelligence"},
        {"CS-102", "Object-Oriented Programming",    4, "Computer Science",       "BS Computer Science"},
        {"CS-225", "Discrete Structures",            3, "Computer Science",       "BS Computer Science"},
        {"CS-350", "Software Engineering",           3, "Computer Science",       "BS Computer Science"},
        {"EE-101", "Circuit Analysis",               4, "Electrical Engineering", "BS Electrical Engineering"},
        {"EE-310", "Embedded Microcontrollers",      3, "Electrical Engineering", "BS Computer Engineering"},
        {"MG-101", "Principles of Accounting",       3, "Management Sciences",    "BBA"},
        {"MG-305", "Financial Analytics",            3, "Management Sciences",    "BBA"}
    };

    const int n = static_cast<int>(sizeof(catalog) / sizeof(catalog[0]));
    for (int i = 0; i < n; ++i) {
        if (bst.insert(catalog[i])) {
            hierarchy.registerCourse(catalog[i]);
        }
    }
}

void loadCampusMap(CampusGraph& graph) {
    // 16 Campus Buildings (IDs 0 .. 15)
    graph.addBuilding("GATE",   "Main Security Gate");          // 0
    graph.addBuilding("ADMIN",  "Administration Block");        // 1
    graph.addBuilding("STDAFF", "Student Affairs Office");      // 2
    graph.addBuilding("LIB",    "Central Library");             // 3
    graph.addBuilding("CS",     "CS Department");               // 4
    graph.addBuilding("EE",     "EE Department");               // 5
    graph.addBuilding("MECH",   "Mechanical Workshop");         // 6
    graph.addBuilding("AUD",    "Main Auditorium");             // 7
    graph.addBuilding("CAFE",   "Central Cafeteria");           // 8
    graph.addBuilding("CLINIC", "Campus Medical Clinic");       // 9
    graph.addBuilding("SPORT",  "Sports Complex");              // 10
    graph.addBuilding("NHOST",  "North Residence Hall");        // 11
    graph.addBuilding("SHOST",  "South Residence Hall");        // 12
    graph.addBuilding("FAC",    "Faculty Offices");             // 13
    graph.addBuilding("ITDC",   "IT Data Center");              // 14
    graph.addBuilding("PRAY",   "Campus Prayer Hall");          // 15

    // 28 Undirected Walkways with realistic distances in metres
    graph.addWalkway(0, 1,  175); // GATE - ADMIN
    graph.addWalkway(0, 2,   95); // GATE - STDAFF
    graph.addWalkway(0, 9,  210); // GATE - CLINIC
    graph.addWalkway(1, 2,   80); // ADMIN - STDAFF
    graph.addWalkway(1, 3,  140); // ADMIN - LIB
    graph.addWalkway(1, 7,  245); // ADMIN - AUD  (few-hop long avenue)
    graph.addWalkway(1, 13, 130); // ADMIN - FAC
    graph.addWalkway(2, 3,   90); // STDAFF - LIB
    graph.addWalkway(2, 9,  115); // STDAFF - CLINIC
    graph.addWalkway(3, 4,   85); // LIB - CS
    graph.addWalkway(3, 5,  125); // LIB - EE
    graph.addWalkway(3, 7,  150); // LIB - AUD
    graph.addWalkway(3, 13,  95); // LIB - FAC
    graph.addWalkway(4, 5,   75); // CS - EE
    graph.addWalkway(4, 8,   90); // CS - CAFE
    graph.addWalkway(4, 14,  65); // CS - ITDC
    graph.addWalkway(5, 6,  110); // EE - MECH
    graph.addWalkway(5, 14,  95); // EE - ITDC
    graph.addWalkway(6, 10, 160); // MECH - SPORT
    graph.addWalkway(7, 8,  105); // AUD - CAFE
    graph.addWalkway(7, 11, 265); // AUD - NHOST (direct perimeter road)
    graph.addWalkway(8, 11, 130); // CAFE - NHOST (shorter courtyard path)
    graph.addWalkway(8, 12, 145); // CAFE - SHOST
    graph.addWalkway(8, 15,  85); // CAFE - PRAY
    graph.addWalkway(9, 12, 190); // CLINIC - SHOST
    graph.addWalkway(10, 11, 155);// SPORT - NHOST
    graph.addWalkway(11, 15, 120);// NHOST - PRAY
    graph.addWalkway(12, 15, 115);// SHOST - PRAY
    // Additional link tying Faculty Offices to Data Center (total = 29 walkways >= 25)
    graph.addWalkway(13, 14, 105);// FAC - ITDC
}

std::string defaultRegistrarNotice() {
    // 692 characters (>= 500 required)
    return
        "OFFICE OF THE REGISTRAR - END OF SEMESTER SCHEDULE & CAMPUS ADVISORY\n"
        "All undergraduate students are advised that final practical and theory "
        "examinations begin on Monday at 09:00 AM across the CS Department, EE "
        "Department, and Main Auditorium. Students must carry a valid university "
        "ID card and cleared fee voucher to enter examination halls.\n"
        "During exam week, the Central Library reading rooms will remain open from "
        "07:30 AM until 11:30 PM daily. Late-night shuttle pickups will operate "
        "every thirty minutes from Central Cafeteria toward North and South "
        "Residence Halls. For transcript or seating queries, submit a request at "
        "the Student Affairs Service Desk before Friday 04:00 PM.";
}

std::string secondaryMaintenanceNotice() {
    // 548 characters (>= 500 required)
    return
        "CAMPUS FACILITIES & IT DATA CENTER NOTICE - PLANNED FIBER MAINTENANCE\n"
        "Campus Network Operations will upgrade backbone optical fiber trenches "
        "along the walkway linking Administration Block, Central Library, and IT "
        "Data Center this Saturday from 06:00 AM to 02:00 PM. Pedestrian traffic "
        "between Administration Block and Central Library will be diverted via "
        "Student Affairs Office. Wi-Fi authentication in Residence Halls and "
        "Faculty Offices may pause briefly for fifteen minutes during switchover. "
        "Please save laboratory work locally ahead of 06:00 AM.";
}

void generateSortDataset(int* outArr, int n, int caseType) {
    // Fixed LCG seed so comparative benchmarks across all 7 algorithms use identical inputs
    unsigned int state = 20261207u;
    auto nextRand = [&state]() -> int {
        state = state * 1664525u + 1013904223u;
        return static_cast<int>((state >> 16) & 0x7FFF);
    };

    if (caseType == 0) { // Random order
        for (int i = 0; i < n; ++i) {
            outArr[i] = 10000 + (nextRand() % 90000);
        }
    } else if (caseType == 1) { // Already sorted (ascending)
        for (int i = 0; i < n; ++i) {
            outArr[i] = 10000 + i * 3;
        }
    } else if (caseType == 2) { // Reverse sorted (descending)
        for (int i = 0; i < n; ++i) {
            outArr[i] = 10000 + (n - i) * 3;
        }
    } else { // Many duplicates (12 repeating grade/score buckets)
        const int buckets[12] = {200, 225, 250, 275, 300, 310, 325, 340, 355, 370, 385, 400};
        for (int i = 0; i < n; ++i) {
            outArr[i] = buckets[nextRand() % 12];
        }
    }
}

const char* sortCaseName(int caseType) {
    switch (caseType) {
        case 0: return "Random Order";
        case 1: return "Already Sorted";
        case 2: return "Reverse Sorted";
        case 3: return "Many Duplicates";
    }
    return "Unknown";
}

} // namespace SeedData

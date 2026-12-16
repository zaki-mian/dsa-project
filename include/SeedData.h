#ifndef SEED_DATA_H
#define SEED_DATA_H

#include "StudentList.h"
#include "ServiceDesk.h"
#include "LookupEngine.h"
#include "CourseCatalog.h"
#include "CampusGraph.h"
#include <string>

namespace SeedData {

void loadStudents(StudentList& list);
void syncHashTables(const StudentList& list,
                    ChainingHashTable& chainHT,
                    OpenAddressingHashTable& linearHT,
                    OpenAddressingHashTable& doubleHT);
void loadServiceTickets(ServiceDesk& desk, const StudentList& list);
void loadCourses(CourseBST& bst, AcademicHierarchy& hierarchy);
void loadCampusMap(CampusGraph& graph);
std::string defaultRegistrarNotice();
std::string secondaryMaintenanceNotice();

// Deterministic dataset generator for Section 6 & 8 sorting evaluation:
// caseType: 0 = Random, 1 = Already Sorted, 2 = Reverse Sorted, 3 = Many Duplicates
void generateSortDataset(int* outArr, int n, int caseType);
const char* sortCaseName(int caseType);

} // namespace SeedData

#endif

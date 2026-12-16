#include "../include/ServiceDesk.h"
#include <iostream>
#include <iomanip>
#include <sstream>

void EditHistory::record(const EditAction& action) {
    undoStack.push(action);
    redoStack.clear();
}

bool EditHistory::undo(StudentList& list, std::string& summaryOut, EditAction* undoneOut) {
    EditAction act;
    if (!undoStack.pop(act)) {
        summaryOut = "Nothing to undo.";
        return false;
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (act.type == EDIT_INSERT) {
        list.removeById(act.after.id);
        oss << "Undid insert: removed ID " << act.after.id << " (" << act.after.name << ").";
    } else if (act.type == EDIT_DELETE) {
        list.insert(act.before);
        oss << "Undid delete: restored ID " << act.before.id << " (" << act.before.name << ").";
    } else if (act.type == EDIT_UPDATE_CGPA) {
        list.updateCgpa(act.before.id, act.before.cgpa);
        oss << "Undid CGPA edit for ID " << act.before.id << ": "
            << act.after.cgpa << " -> " << act.before.cgpa << ".";
    }

    redoStack.push(act);
    if (undoneOut) *undoneOut = act;
    summaryOut = oss.str();
    return true;
}

bool EditHistory::redo(StudentList& list, std::string& summaryOut, EditAction* redoneOut) {
    EditAction act;
    if (!redoStack.pop(act)) {
        summaryOut = "Nothing to redo.";
        return false;
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (act.type == EDIT_INSERT) {
        list.insert(act.after);
        oss << "Redid insert: added ID " << act.after.id << " (" << act.after.name << ").";
    } else if (act.type == EDIT_DELETE) {
        list.removeById(act.before.id);
        oss << "Redid delete: removed ID " << act.before.id << " (" << act.before.name << ").";
    } else if (act.type == EDIT_UPDATE_CGPA) {
        list.updateCgpa(act.after.id, act.after.cgpa);
        oss << "Redid CGPA edit for ID " << act.after.id << ": "
            << act.before.cgpa << " -> " << act.after.cgpa << ".";
    }

    undoStack.push(act);
    if (redoneOut) *redoneOut = act;
    summaryOut = oss.str();
    return true;
}

void EditHistory::clear() {
    undoStack.clear();
    redoStack.clear();
}

ServiceDesk::ServiceDesk() : nextTicketNo(1001), totalServed(0) {}

int ServiceDesk::submit(int studentId, const std::string& studentName,
                        const std::string& category, const std::string& note) {
    int assigned = nextTicketNo++;
    ServiceTicket t(assigned, studentId, studentName, category, note);
    ticketQueue.enqueue(t);
    return assigned;
}

bool ServiceDesk::serveNext(ServiceTicket& out) {
    if (!ticketQueue.dequeue(out)) return false;
    ++totalServed;
    return true;
}

bool ServiceDesk::viewNext(ServiceTicket& out) const {
    return ticketQueue.peek(out);
}

void ServiceDesk::displayPending() const {
    if (ticketQueue.isEmpty()) {
        std::cout << "  No pending requests at the service desk.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(8) << "Ticket"
              << std::setw(10) << "Stud.ID"
              << std::setw(22) << "Name"
              << std::setw(16) << "Category"
              << "Summary\n";
    ticketQueue.forEach([](const ServiceTicket& t, int) {
        std::cout << "  #" << std::left << std::setw(7) << t.ticketNo
                  << std::setw(10) << t.studentId
                  << std::setw(22) << t.studentName
                  << std::setw(16) << t.category
                  << t.note << "\n";
    });
}

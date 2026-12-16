#ifndef SERVICE_DESK_H
#define SERVICE_DESK_H

#include "Models.h"
#include "Stack.h"
#include "Queue.h"
#include "StudentList.h"
#include <string>

/*
 * Module M2: EditHistory (Two-Stack Undo/Redo) & ServiceDesk (FIFO Request Queue)
 *
 * EditHistory Operations:
 *   record(action)        - Pushes edit onto undoStack, clears redoStack.  Time: O(r) where r = redo size (O(1) amortized)
 *   undo(list, msg, act)  - Pops undoStack, reverts edit on list.          Time: O(n) list lookup, O(1) stack ops
 *   redo(list, msg, act)  - Pops redoStack, re-applies edit on list.       Time: O(n) list lookup, O(1) stack ops
 *
 * ServiceDesk Operations:
 *   submit(sid, name, cat, note) - Enqueues new ticket at tail.            Time: O(1)
 *   serveNext(out)               - Dequeues oldest ticket from head.       Time: O(1)
 *   viewNext(out)                - Peeks oldest pending ticket.            Time: O(1)
 *   pendingCount()               - Returns active queue length.            Time: O(1)
 *   displayPending()             - Prints waiting tickets in FIFO order.   Time: O(k)
 */

class EditHistory {
private:
    Stack<EditAction> undoStack;
    Stack<EditAction> redoStack;

public:
    EditHistory() = default;

    void record(const EditAction& action);
    bool undo(StudentList& list, std::string& summaryOut, EditAction* undoneOut = nullptr);
    bool redo(StudentList& list, std::string& summaryOut, EditAction* redoneOut = nullptr);

    bool canUndo() const { return !undoStack.isEmpty(); }
    bool canRedo() const { return !redoStack.isEmpty(); }
    int undoCount() const { return undoStack.size(); }
    int redoCount() const { return redoStack.size(); }
    void clear();
};

class ServiceDesk {
private:
    Queue<ServiceTicket> ticketQueue;
    int nextTicketNo;
    int totalServed;

public:
    ServiceDesk();

    int submit(int studentId, const std::string& studentName,
               const std::string& category, const std::string& note);
    bool serveNext(ServiceTicket& out);
    bool viewNext(ServiceTicket& out) const;

    int pendingCount() const { return ticketQueue.size(); }
    int servedCount() const { return totalServed; }
    bool isEmpty() const { return ticketQueue.isEmpty(); }
    void displayPending() const;
};

#endif

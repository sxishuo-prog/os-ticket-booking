#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <string>

using namespace std;

// ===== Shared resource =====
int total_tickets = 5;   // remaining tickets
int sold_count    = 0;   // successfully sold (deliberately UNSYNCED -> race point)

// No synchronisation: read-modify-write is not atomic -> race condition
void book_ticket(int user_id)
{
    if (total_tickets > 0)
    {
        this_thread::sleep_for(chrono::milliseconds(30)); // enlarge the race window
        total_tickets--;
        sold_count++;

        // build one string, then print once -> avoid interleaved cout fragments
        string msg = "User " + to_string(user_id)
                   + " booked a ticket. Remaining tickets: "
                   + to_string(total_tickets) + "\n";
        cout << msg;
    }
    else
    {
        string msg = "User " + to_string(user_id) + ": No tickets left!\n";
        cout << msg;
    }
}

int main()
{
    vector<thread> users;
    const int user_count    = 10;
    const int start_tickets = total_tickets;

    cout << "===== Online Ticket Booking (NO SYNCHRONISATION) =====" << endl;
    cout << "Total tickets at start: " << start_tickets << "\n" << endl;

    for (int i = 1; i <= user_count; i++)
        users.emplace_back(book_ticket, i);

    for (auto &t : users)
        t.join();

    cout << "\n---------- Results ----------" << endl;
    cout << "Tickets sold   (actual): " << sold_count    << endl;
    cout << "Tickets sold   (expect): " << start_tickets << endl;
    cout << "Final remaining tickets: " << total_tickets << endl;

    if (sold_count != start_tickets || total_tickets != 0)
        cout << ">>> DATA INCONSISTENCY DETECTED (race condition)!" << endl;
    else
        cout << ">>> This run happened to be correct. Re-run to reproduce the bug." << endl;

    return 0;
}

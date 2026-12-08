#include <iostream>
#include "GTS.h"
#include "utils.h"

using namespace std;

void printMenu() {
    cout << "Menu" << endl;
    cout << "1. Add a pipe" << endl;
    cout << "2. Add CS" << endl;
    cout << "3. View all objects" << endl;
    cout << "4. Edit a pipe" << endl;
    cout << "5. Edit a CS" << endl;
    cout << "6. Delete a pipe" << endl;
    cout << "7. Delete a CS" << endl;
    cout << "8. Search pipes" << endl;
    cout << "9. Search CS" << endl;
    cout << "10. Batch edit pipes" << endl;
    cout << "11. Save" << endl;
    cout << "12. Load" << endl;
    cout << "13. Connect CS with a pipe" << endl;
    cout << "14. Disconnect a pipe" << endl;
    cout << "15. Topological sort" << endl;
    cout << "0. Exit" << endl;
}

int main() {
    GTS gts;

    while (true) {
        printMenu();

        switch (readInt("Choose one: ", 0, 15)) {
        case 1:
            gts.addPipe();
            break;

        case 2:
            gts.addCS();
            break;

        case 3:
            gts.printAll();
            break;

        case 4:
            gts.editPipe();
            break;

        case 5:
            gts.editCS();
            break;

        case 6:
            gts.deletePipe();
            break;

        case 7:
            gts.deleteCS();
            break;

        case 8:
            gts.searchPipes();
            break;

        case 9:
            gts.searchCS();
            break;

        case 10:
            gts.batchEditPipes();
            break;

        case 11:
            gts.save();
            break;

        case 12:
            gts.load();
            break;

        case 13:
            gts.connect();
            break;

        case 14:
            gts.disconnect();
            break;

        case 15:
            gts.printTopologicalSort();
            break;

        case 0:
            return 0;
        }
    }
}
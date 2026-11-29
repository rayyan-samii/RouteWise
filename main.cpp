#include "head.h"
#include<Windows.h>
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
#define color(x)SetConsoleTextAttribute(h,x);
void menu() {
    system("color E3");
    cout << "\n                              =========================================\n";
    cout << "                                      ROUTEWISE DELIVERY SYSTEM\n";
    cout << "                              =========================================\n";
    color(14 * 16 + 0);
    cout << " 1. Register Customer\n";
    cout << " 2. Register Parcel\n";
    cout << " 3. Search Parcel\n";
    cout << " 4. Add Normal Delivery Request\n";
    cout << " 5. Add Urgent Delivery Request\n";
    cout << " 6. Process Next Delivery\n";
    cout << " 7. Mark Parcel as Delivered\n";
    cout << " 8. Undo Last Operation\n";
    cout << " 9. Display Pending Deliveries\n";
    cout << "10. Display Parcel Records\n";
    cout << "11. Display City Network\n";
    cout << "12. BFS Network Traversal\n";
    cout << "13. DFS Network Traversal\n";
    cout << "14. Find Shortest Delivery Route\n";
    cout << "15. Generate Minimum Delivery Network\n";
    cout << "16. Compare BST and AVL Performance\n";
    cout << "17. Display System Statistics\n";
    cout << "18. Exit\n";
}

int main() {
    dsys app;
    system("color E3");
    while (true) {
        menu();
        
        int choice;
        color(14 * 16 + 2);
        cout << "\nENTER CHOICE   :";
        cin >> choice;
        switch (choice) {
        case 1:  app.regcus();         break;
        case 2:  app.regpar();         break;
        case 3:  app.findpar();        break;
        case 4:  app.addreq(false);    break;
        case 5:  app.addreq(true);     break;
        case 6:  app.process();        break;
        case 7:  app.deliver();        break;
        case 8:  app.undo();           break;
        case 9:  app.showpend();       break;
        case 10: app.showrec();        break;
        case 11: app.citynet();        break;
        case 12: app.travnet(true);    break;
        case 13: app.travnet(false);   break;
        case 14: app.route();          break;
        case 15: app.minnet();         break;
        case 16: app.cmptree();        break;
        case 17: app.stats();          break;
        }
    }
    color(14 * 16 + 2);
    cout << "Goodbye!\n";
    return 0;
}
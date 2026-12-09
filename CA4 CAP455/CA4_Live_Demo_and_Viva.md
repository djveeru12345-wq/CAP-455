# CA4 live demo and viva

The included sample contains IDs 201, 202 and 203, with prices 80, 60 and 100. IDs 201 and 202 are active, 203 is closed. Use a copy of the submission folder for the demo so the original sample remains intact.

## Demo sequence

| Option | Action / input | Expected result |
|---|---|---|
| 2 | Display all | Three sample trucks |
| 1 | 204, Demo Truck, Gate 3, Tea, 30, A | New truck saved |
| 1 | Repeat the same details | Duplicate ID exception |
| 3 | 204 | Search returns Demo Truck |
| 7 | Sort by price | Demo Truck appears first |
| 8 | Active trucks | 3 active, 1 closed |
| 4 | 204, Y; repeat ID and details with price 40 | Updated successfully |
| 1 | 205, Invalid Truck, Gate 3, Tea, -5, A | Invalid truck details exception |
| 5 | 204, N | Delete cancelled |
| 5 | 204, Y | Record deleted |
| 6 | OOP concept demo | Derived classes, virtual dispatch, operators and conversion |
| 9 | Export CSV | Open foodtruck.csv |
| 10 | Backup | foodtruck_backup.dat created |
| 11 | Exit; rerun and search 204 | Record not found; original sample persists |

## Viva questions with short answers

1. What is CRUD? Create, Read, Update, Delete.
2. What is exception handling? Handling runtime errors using try, throw and catch without unnecessarily terminating the menu.
3. What is TruckException? A custom class derived from std::exception; what() returns the error message.
4. What is a function template? A generic function, e.g. readValue<int> and readValue<char>, that works with different types.
5. What is a class template? A generic class, e.g. RecordStore<T>, that stores records of a chosen type.
6. What is STL? Standard Template Library; containers and algorithms for reusable operations.
7. What is vector? A dynamic sequence container that supports indexing and random access.
8. What is list? A linked sequence container; here it holds active truck records.
9. What does sort do? Sorts vector records by price using overloaded operator<.
10. What does find_if do? Returns an iterator to the first record satisfying the ID condition, or end() if not found.
11. What does count_if do? Counts records satisfying the active-status condition.
12. Why use binary files? To preserve fixed-size records across restarts.
13. What are seekg and seekp? Set the file read and write positions, respectively.
14. What is a virtual function? It enables runtime polymorphism; display() is overridden in the derived classes.
15. Why is the destructor virtual? It allows safe deletion of a derived object through a base-class pointer.
16. What is operator overloading? Giving operators special behavior for user-defined types, such as comparing FoodTruck prices with <.
17. Why use CSV and backup? CSV allows spreadsheet viewing; backup preserves a separate binary copy.
18. What is the unique key? A positive truck ID. Duplicate IDs are rejected.
19. How is deletion performed? Remove the matching record from the vector, write a temporary file, and replace the original with recovery handling after confirmation.
20. What did CA4 add? Exceptions, templates, STL, sorting/counting, export and backup, retaining CRUD and earlier OOP concepts.

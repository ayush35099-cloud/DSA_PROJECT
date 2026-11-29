# Visual Demonstrations and Console Previews

This directory contains visual previews and documentation demonstrating the interactive console interface of the **Railway Platform Allocation & Train Scheduling System**.

---

## 1. Main Navigation Menu

```text
========================================
 RAILWAY PLATFORM ALLOCATION SYSTEM
========================================
1. Add Incoming Train
2. Allocate Platform
3. View All Trains
4. View Waiting Trains
5. View Platform Status
6. Update Train Delay
7. Mark Train as Departed
8. Cancel Train
9. Search Train
10. Display Min-Heap
11. Scheduling Report
12. Exit
----------------------------------------
Enter your choice:
```

---

## 2. Platform Status & Live Berth Occupancy

```text
=== STATION PLATFORM LIVE OCCUPANCY STATUS ===
Available: 3 | Occupied: 2 | Total Platforms: 5

Platform    Status        Train No    Train Name                Assigned At     Exp. Departure  
------------------------------------------------------------------------------------------------
Platform 1  OCCUPIED      11001       Medical Relief Special    07:30           07:50           
Platform 2  OCCUPIED      22436       Vande Bharat Express      06:15           06:35           
Platform 3  AVAILABLE     ---         ---                       ---             ---             
Platform 4  AVAILABLE     ---         ---                       ---             ---             
Platform 5  AVAILABLE     ---         ---                       ---             ---             
------------------------------------------------------------------------------------------------
```

---

## 3. Min-Heap Priority Queue Inspection & Binary Tree Representation

```text
=== MIN-HEAP ARRAY REPRESENTATION (Priority Queue) ===
Total Queued Trains: 5 / 250

Idx   Train No  Train Name              Priority          Arr. Time   Dep. Time   Parent    Left    Right   
--------------------------------------------------------------------------------------------------
[0]   12301     Howrah Rajdhani Exp     2 - Superfast     06:30       06:50       ROOT      [1]     [2]     
[1]   12002     Bhopal Shatabdi Exp     2 - Superfast     07:15       07:40       [0]       [3]     [4]     
[2]   12616     Grand Trunk Express     3 - Express       08:00       08:30       [0]       -       -       
[3]   64551     Ghaziabad Delhi EMU     4 - Passenger     08:15       08:45       [1]       -       -       
[4]   90012     Tughlakabad Container   5 - Freight       05:45       06:45       [1]       -       -       
--------------------------------------------------------------------------------------------------

=== MIN-HEAP COMPLETE BINARY TREE VISUALIZATION ===
Level 0 (Root): [#12301 | P2 @06:30] 
Level 1: [#12002 | P2 @07:15] [#12616 | P3 @08:00] 
Level 2: [#64551 | P4 @08:15] [#90012 | P5 @05:45] 

Tree Parent-Child Linkage:
  Node [0] Train #12301 (Howrah Rajdhani Exp)
     |-- Left Child  [1]: Train #12002 (P2, 07:15)
     \-- Right Child [2]: Train #12616 (P3, 08:00)
  Node [1] Train #12002 (Bhopal Shatabdi Exp)
     |-- Left Child  [3]: Train #64551 (P4, 08:15)
     \-- Right Child [4]: Train #90012 (P5, 05:45)
```

---

## 4. Train Departure and Automatic Dispatch

```text
=== MARK TRAIN AS DEPARTED ===

  [DEPARTURE CONFIRMED]
  Train #11001 successfully departed. Platform 1 released.
  [AUTO-DISPATCH] Platform 1 immediately allocated to waiting Train #12301 (Howrah Rajdhani Exp) [Priority: 2].
```

---

## 5. Adding Custom Screenshots

To capture live terminal images on Windows:
1. Run `.\railway_system.exe`.
2. Press `Win + Shift + S` or `Alt + PrtScn`.
3. Save the PNG image files into this `screenshots/` directory (e.g., `menu.png`, `platform_status.png`, `heap_tree.png`).

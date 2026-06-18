# 🚂 Train Platform Allocation System

A complete Train Platform Allocation System built with **C++** (backend logic) and **HTML/CSS/JavaScript** (frontend dashboard).

---

## 📁 Project Structure

```
train_platform_allocation/
├── cpp/
│   └── train_allocation.cpp     # C++ backend
├── frontend/
│   └── index.html               # Full frontend (HTML + CSS + JS)
└── README.md
```

---

## 🔧 Data Structures Used

### 1. `std::map<int, Platform>` (C++) / `Map()` (JS)
- Stores platform information keyed by platform number
- O(log n) lookup, insertion, deletion
- Maintains sorted order of platforms

### 2. Priority Queue (`std::priority_queue` in C++ / sorted array in JS)
- Stores waiting trains when all platforms are occupied
- Trains sorted by priority: **Express (1) > Passenger (2) > Local (3) > Freight (4)**
- Ensures high-priority trains get platforms first when one becomes free

---

## ⚙️ How to Run

### C++ Backend
```bash
cd cpp/
g++ -std=c++17 -o train_allocation train_allocation.cpp
./train_allocation
```

### Frontend
Simply open `frontend/index.html` in any modern browser.
No server needed — fully client-side.

---

## 🎯 Features

| Feature | Description |
|---|---|
| Platform Allocation | Assigns free platform to incoming train |
| Priority Queue | Waiting trains served by priority (Express first) |
| Platform Freeing | When train departs, next from queue is auto-assigned |
| Live Dashboard | Real-time status board with occupied/free platforms |
| Activity Log | Chronological log of all system events |
| Demo Data | Load 6 sample trains instantly |
| Stats Panel | Occupied, free, waiting, total allocated counts |

---

## 📊 Algorithm Flow

```
Train Arrives
     │
     ▼
Free Platform? ─── YES ──► Allocate (map lookup O(log n))
     │
    NO
     │
     ▼
Add to Priority Queue (sorted by train type priority)
     │
     ▼
When any platform is freed:
     │
     ▼
Queue empty? ─── NO ──► Dequeue highest priority train → Allocate
     │
    YES
     │
     ▼
Platform remains free
```

---

## 🖥️ Frontend Highlights

- Dark industrial UI with amber accent color scheme
- Live clock and real-time stats
- Platform cards showing train details, time bar, type badges
- Priority-sorted waiting queue display
- Toast notifications for every action
- Activity log with color-coded event types

---

*Project developed for academic evaluation — Train Platform Allocation using DSA concepts.*

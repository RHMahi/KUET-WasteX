<div align="center">

<img src="WasteXlogo.png" alt="KUET WasteX logo" width="140">

# KUET WasteX

A waste collection system for the KUET campus. It tracks how full each bin is, decides which one to empty first, and finds the shortest way to get there.

![C++17](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus&logoColor=white)
![Node.js](https://img.shields.io/badge/Node.js-no_npm_packages-6DA55F?logo=nodedotjs&logoColor=white)
![Leaflet](https://img.shields.io/badge/Leaflet-1.9-199900?logo=leaflet&logoColor=white)
![OpenStreetMap](https://img.shields.io/badge/OpenStreetMap-data-7EBC6F?logo=openstreetmap&logoColor=white)

[Live demo](https://kuet-wastex.onrender.com/) · [Run it](#running-it) · [How it works](#how-it-works) · [Data structures](#data-structures-and-algorithms) · [Screenshots](#screenshots) · [Team](#project-team)

</div>

## About

Bins on a campus don't fill at the same speed. The one outside the cafeteria can overflow by noon while another stays nearly empty all week, and a truck on a fixed round treats them the same. We built WasteX for our coursework at Khulna University of Engineering & Technology to send the truck where it is needed first.

There are two programs, and both work on the same data file:

- a C++17 console app, where we wrote the data structures by hand (linked list, stack, queue, heap, BST, graph, Dijkstra, merge sort, binary search)
- a web dashboard with a Node.js server and a live OpenStreetMap view of the bins and the truck

The campus is modelled as 15 locations joined by 29 roads, with distances in kilometres.

## Live demo

https://kuet-wastex.onrender.com/

There is also a [project page](https://rhmahi.github.io/KUET-WasteX/) that loads right away. Its files are in `docs/`.

Demo logins for the User and Driver roles are on the sign-in card, under "Demo accounts". You can also create your own User account.

The site runs on Render's free plan. If nobody has opened it for 15 minutes it goes to sleep, and the next visit takes about a minute to load. Anything you change there is wiped when the server restarts.

## What each role can do

**Admin**

- See bin counts, open requests, collection history and statistics
- Add, edit, delete, sort and search bins
- Assign drivers to requests, or cancel them
- Add and remove User, Driver and Admin accounts
- Add roads, run BFS, DFS and shortest path on the campus graph, and place locations on the map

**User**

- Sign up and find the nearest bins by walking distance
- Report a full bin or ask for a pickup
- Track a request by its ID or bin ID

**Driver**

- See assigned requests and the bins ranked by priority
- Run a smart collection round, or mark one bin as collected
- Find the shortest route between two locations

The web dashboard adds a map for all three roles. Admins and drivers can also play the truck's route on it.

## Running it

Clone the repository first:

```
git clone https://github.com/RHMahi/KUET-WasteX.git
cd KUET-WasteX
```

### Console app (Windows)

You need `g++` with C++17 support, such as MinGW-w64. The app uses `windows.h` and `conio.h`, so it only builds for Windows.

Double-click `WasteX.bat` to build and start it, or do it yourself:

```
g++ -std=c++17 main.cpp Graph.cpp LinkedList.cpp -o KUETWasteX.exe
KUETWasteX.exe
```

`make` and `make WasteX` work too. `setup.bat` adds the folder to your PATH so you can type `WasteX` from anywhere, and `clear.bat` deletes the saved data.

### Web dashboard

You need Node.js. There is nothing to install with npm.

```
node webui/server.js
```

Open http://localhost:3000. On Windows, `start-webui.bat` does both steps. Set the `PORT` environment variable if 3000 is taken.

### Deploying to Render

Create a Web Service from the repository with these settings:

| Setting | Value |
| --- | --- |
| Root directory | `webui` |
| Build command | `echo "No build required"` |
| Start command | `node server.js` |

Render sets `PORT` itself.

## How it works

```mermaid
flowchart LR
    CLI["C++ console app"] <--> DB[("wastex_data.txt")]
    API["Node.js server"] <--> DB
    MAP["Campus map data"] --> API
    UI["Browser"] <-->|"JSON API"| API
    OSM["OpenStreetMap tiles"] --> UI
```

The web server does not call the C++ program. The same algorithms are written again in JavaScript in `webui/data.js`, and the two sides only share the data file. The console app reads that file once at startup, while the server reads it on every request. If you edit data in both at the same time, the last save wins, so run one at a time.

### Which bin goes first

Each bin has a fill level and a fill rate per hour. Its priority is:

```
priority = fill × 0.6 + fill rate × 0.4
```

| Fill level | Status |
| --- | --- |
| 90% and above | `CRITICAL` |
| 75% to 89% | `HIGH` |
| 50% to 74% | `MODERATE` |
| Below 50% | `NORMAL` |

### A smart collection round

1. Every bin that isn't empty goes into the max-heap.
2. The top bin comes out, and Dijkstra finds the shortest route to it from where the truck is.
3. The bin is emptied, its open requests are marked completed, and the pickup is added to the history.
4. This repeats until the heap is empty. Then the truck drives back to where it started.

### Routes on the map

The campus graph decides the order of stops. To draw the route, the server builds a second graph from the OpenStreetMap roads in `webui/mapdata/`, snaps each stop to the nearest road point and runs Dijkstra on that.

## Data structures and algorithms

| What | Where | Used for |
| --- | --- | --- |
| Linked list | `LinkedList.h`, `LinkedList.cpp` | Collection history, newest first |
| Stack | `Stack.h` | Turning Dijkstra's backwards path the right way round |
| Queue | `Queue.h` | Bins waiting for pickup, first come first served |
| Max-heap | `PriorityQueue.h` | Choosing the next bin to collect |
| Binary search tree | `BST.h` | The 15 campus locations, listed in order |
| Weighted graph | `Graph.h`, `Graph.cpp` | Campus roads, with BFS and DFS |
| Dijkstra | `Dijkstra.h` | Shortest routes and nearby bins |
| Merge sort, binary search | `SortSearch.h` | Sorting bins and finding one by ID, with a comparison count |

## Data file

`wastex_data.txt` is plain text. Each section starts with a tag and a row count, and fields are split by `|`.

```
WASTEX_DATA_V1
NEXTID|110
LOCATION|Cafeteria
BINCOUNT|15
B01|Cafeteria|85.00|4.00
...
```

| Section | Fields in each row |
| --- | --- |
| `BINCOUNT` | bin ID, location, fill level, fill rate |
| `USERCOUNT` | username, password hash, role, full name |
| `REQCOUNT` | request ID, bin ID, location, priority, status, requested by, driver |
| `HISTCOUNT` | bin ID, location, description |
| `ROADCOUNT` | from, to, distance in km |
| `QCOUNT` | bin ID |

`NEXTID` is the next request number and `LOCATION` is where the truck is. Passwords are stored as salted SHA-256 hashes. If the file is missing, either program creates a new one with sample data. If the file is there but its header can't be read, a copy is kept as `wastex_data.txt.bak` first.

## Screenshots

### Web dashboard

| | |
| --- | --- |
| ![Landing page with role tabs for Admin, User and Driver over the KUET campus background](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010751.png>) | ![Branded loading interstitial with the WasteX logo and progress bar](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 005728.png>) |
| *Landing page: role tabs for Admin, User and Driver over the KUET campus background.* | *Branded loading interstitial shown while a session opens.* |
| ![Loading interstitial with idle trail fragments in view](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010835.png>) | ![Admin dashboard with live counts, bin summary and collection overview](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010857.png>) |
| *The loading interstitial, with idle trail fragments in view.* | *Admin dashboard: live counts, bin status summary and collection overview.* |
| ![Admin dashboard top section, second capture](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 005656.png>) | ![System statistics with aggregated analytics](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010941.png>) |
| *Admin dashboard, second view.* | *System statistics: aggregated analytics across bins, requests and users.* |
| ![Live tracking map with bins, planned route and truck position on OpenStreetMap](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010848.png>) | ![Campus road network rendered on a real OpenStreetMap base layer](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010914.png>) |
| *Live tracking map: bins, planned route and truck position on OpenStreetMap.* | *Campus road network over a real OpenStreetMap base layer. Admins place campus locations on the map.* |
| ![Schematic view of the weighted campus graph](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 010927.png>) | ![Schematic network with a Dijkstra shortest route highlighted](<WasteX_Report_Screenshots_webui/Screenshot 2026-10-19 011114.png>) |
| *Schematic view of the weighted campus graph: 15 locations, 29 roads.* | *A Dijkstra search from a source node, with the shortest route highlighted and the destination marked.* |

### Console app

These are some of the 45 screenshots in `WasteX_Report_Screenshots_console/`.

| | |
| --- | --- |
| ![Main menu with role selection and data file load message](<WasteX_Report_Screenshots_console/01_Main_Menu.png>) | ![Admin sign in](<WasteX_Report_Screenshots_console/03_Admin_Login_Success.png>) |
| *Startup: role selection (Admin, User, Driver) with saved data loaded from `wastex_data.txt`.* | *Admin sign-in.* |
| ![Admin dashboard menu](<WasteX_Report_Screenshots_console/11_Admin_Dashboard.png>) | ![Bin details screen](<WasteX_Report_Screenshots_console/13_Bin_Details.png>) |
| *Admin dashboard.* | *Bin details: fill level, fill rate, status and priority.* |
| ![All collection requests](<WasteX_Report_Screenshots_console/22_View_All_Requests.png>) | ![Assigning a driver to a request](<WasteX_Report_Screenshots_console/23_Assign_Driver_Screen.png>) |
| *Collection requests with priority and status.* | *Assigning a driver to a collection request.* |
| ![Collection history from the linked list](<WasteX_Report_Screenshots_console/27_Collection_History.png>) | ![Nearby bins ordered by shortest distance](<WasteX_Report_Screenshots_console/29_Nearby_Bins.png>) |
| *Collection history, stored as a linked list.* | *Nearby bins ordered by Dijkstra shortest-path distance.* |
| ![Bins sorted by fill level with merge sort](<WasteX_Report_Screenshots_console/35_Sort_By_Fill.png>) | ![Binary search for a bin by ID](<WasteX_Report_Screenshots_console/39_Binary_Search_Bin.png>) |
| *Bins sorted by fill level using merge sort.* | *Binary search by bin ID, showing the number of comparisons.* |
| ![Campus road network adjacency listing](<WasteX_Report_Screenshots_console/41_Display_Graph.png>) | ![Dijkstra shortest route output](<WasteX_Report_Screenshots_console/44_Dijkstra_Shortest_Route.png>) |
| *Campus road network: weighted adjacency list built from `Graph.cpp`.* | *Dijkstra shortest route between two campus locations.* |

## Project layout

```
main.cpp                    menus and the Admin, User and Driver panels
*.h, Graph.cpp,
LinkedList.cpp              data structures, models and file storage
wastex_data.txt             data shared by both programs
Makefile, *.bat             build and run scripts
webui/server.js             HTTP server and JSON API
webui/data.js               data file access and the algorithms in JavaScript
webui/public/               the web page: HTML, CSS and JavaScript
docs/                       project page for GitHub Pages
webui/mapdata/              campus roads, buildings and locations from OpenStreetMap
WasteX_Report_Screenshots_* screenshots used above
```

## Known limits

- Login sessions live in the server's memory, so everyone has to sign in again after a restart. A session lasts 12 hours at most.
- It is still a demo, so don't put real data in it.
- The truck on the map is a simulation. No GPS device is connected.
- OpenStreetMap only has 5 of our 15 locations by name (Administration, Cafeteria, A.E.H, K.A.H and R.H). An admin has to place the other 10 on the map before their bins and roads show up there.
- The console app shows up to 100 bins. Any extra ones stay in the data file.
- Map tiles and Leaflet load from the internet, so the map needs a connection.

## What we want to add

- Fill levels and truck position from actual sensors
- CSV or PDF export of the statistics
- Scheduled pickups

## Project team

<div align="center">

| | |
| --- | --- |
| <img src="Rahat%20Hasan%20Mahi.png" width="140" alt="Rahat Hasan Mahi"> | <img src="webui/public/founder-ayesha-yesmin.jpg" width="140" alt="Ayesha Yesmin Moumita"> |
| **Rahat Hasan Mahi** | **Ayesha Yesmin Moumita** |
| Student ID: 2407101 | Student ID: 2407104 |
| B.Sc. Engineering in Computer Science and Engineering | B.Sc. Engineering in Computer Science and Engineering |
| Khulna University of Engineering & Technology (KUET) | Khulna University of Engineering & Technology (KUET) |
| Khulna, Bangladesh | Khulna, Bangladesh |
| Email: mahi2407101@stud.kuet.ac.bd | Email: moumita2407104@stud.kuet.ac.bd |
| GitHub: [@RHMahi](https://github.com/RHMahi) &nbsp;·&nbsp; [LinkedIn](https://bd.linkedin.com/in/rahat-hasan-mahi) | GitHub: [@ayeshaawoM](https://github.com/ayeshaawoM) &nbsp;·&nbsp; [LinkedIn](https://bd.linkedin.com/in/ayesha-yesmin-moumita-a3a37b397) |

**Founder team. Developed together from the first line of code to the report.**

</div>

## Credits

Map data © [OpenStreetMap](https://www.openstreetmap.org/copyright) contributors, ODbL 1.0. The map is drawn with [Leaflet](https://leafletjs.com/).

This is a university coursework project and has no license file yet.

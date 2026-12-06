// Real-Life & Software Systems Applications:
// File Systems: Your computer's directory structure (C:\ > Users > Desktop > DSA_Notes) is a hierarchical tree.
// HTML/DOM Tree: Browsers represent web pages as a tree of HTML tags (<html> -> <body> -> <div> -> <p>).
// Database Indexing: Databases like MySQL, PostgreSQL, and Oracle store indices using B-Trees and B+ Trees to locate records in milliseconds among billions of rows.
// Routing Protocols: Network routers use spanning trees to prevent data packets from looping endlessly.
// Depth of a node: The number of edges from the root down to that node. 
// Height of a node: The number of edges on the longest downward path from that node to a leaf. 
// Height of the Tree: The height of the root node

// ---------------- BINARY TREE PROPERTIES ----------------
// (Height h is counted in EDGES, root is at level 0)
//
// Property 1: Max nodes at level i = 2^i
//   Level 0: 2^0 = 1 node
//   Level 1: 2^1 = 2 nodes
//   Level 2: 2^2 = 4 nodes
//
// Property 2: Max total nodes in a binary tree of height h
//   Sum the geometric progression of all levels from 0 to h:
//   N_max = 2^0 + 2^1 + 2^2 + ... + 2^h = 2^(h+1) - 1
//   Example: h = 3 -> 2^(3+1) - 1 = 16 - 1 = 15 nodes
//
// Property 3: Minimum height for a tree with n nodes
//   To make the tree as short as possible, pack it as a Complete Binary Tree:
//   h_min = floor(log2(n))
//   Example: n = 7 -> floor(log2 7) = floor(2.807) = 2
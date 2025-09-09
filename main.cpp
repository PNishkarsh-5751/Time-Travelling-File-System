#include "header.hpp"
#include "hash_header.hpp"
#include "heap_header.hpp"

// int main()
// {

// createfile("DASSI");
// createfile("nehli");
// createfile("atthi");
// readfile("DASSI");
// TreeNode* curr_version= allfiles["DASSI"]->active_version;
// cout<<"pointer to curr verison"<<curr_version<<endl;
// cout<<"create time stamp"<<curr_version->created_timestamp<<endl;
// cout<<"snapshot time stamp"<<curr_version->snapshot_timestamp<<endl;
// // cout<<endl<<endl;
// // //active pointer not being updated. why?

// // insertdata("DASSI","LOLOLOLOL");
// // //new version created- i believe new create timestamp and null for snapshot

// // TreeNode* curr_version1= allfiles["DASSI"]->active_version;
// // cout<<"pointer to curr version:"<<curr_version1<<endl;
// // cout<<"create time stamp"<<curr_version1->created_timestamp<<endl;
// // cout<<"snapshot time stamp"<<curr_version1->snapshot_timestamp<<endl;
// // cout<<endl<<endl;
// // readfile("DASSI");
// // snapshot("DASSI", "hoihoihoihoi");
// // TreeNode* curr_version2= allfiles["DASSI"]->active_version;
// // cout<<"pointer to curr version:"<<curr_version2<<endl;
// // cout<<"create time stamp"<<curr_version2->created_timestamp<<endl;
// // cout<<"snapshot time stamp"<<curr_version2->snapshot_timestamp<<endl;

// // cout<<issnapshot(curr_version1);

// //     return 0;
// // }

// // --- MAIN FUNCTION TO HANDLE USER INPUT ---
// int main() {
//     string line;

//     cout << "Time-Travelling File System Initialized." << endl;
//     cout << "Available Commands: createfile, readfile, insertdata, updatedata, snapshot, exit" << endl;

//     while (true) {
//         cout << "> ";
//         // Read an entire line of input. This is important for handling content with spaces.
//         if (!getline(cin, line)) {
//             break; // Exit on Ctrl+D or end-of-file
//         }

//         // Use a stringstream to easily break the line into words.
//         stringstream ss(line);
//         string command, filename, content;

//         // The first word on the line is always the command.
//         ss >> command;

//         // This block checks the command and calls the appropriate global function.
//         if (command == "createfile") {
//             // Expect one more word: the filename.
//             if (ss >> filename) {
//                 createfile(filename);
//             } else {
//                 // Handle incorrect input: the user forgot the filename.
//                 cout << "Error: createfile command requires a filename." << endl;
//             }
//         } else if (command == "readfile") {
//             if (ss >> filename) {
//                 readfile(filename);
//             } else {
//                 cout << "Error: readfile command requires a filename." << endl;
//             }
//         } else if (command == "insertdata") {
//             if (ss >> filename) {
//                 // 'ws' manipulator skips any leading whitespace.
//                 // 'getline' then reads everything that's left into the 'content' string.
//                 getline(ss >> ws, content);

//                 if (content.empty()) {
//                      cout << "Error: insertdata command requires content." << endl;
//                 } else {
//                     insertdata(filename, content);
//                 }
//             } else {
//                 cout << "Error: insertdata command requires a filename and content." << endl;
//             }
//         } else if (command == "updatedata") {
//             if (ss >> filename) {
//                 getline(ss >> ws, content);
//                 if (content.empty()) {
//                      cout << "Error: updatedata command requires content." << endl;
//                 } else {
//                     updatedata(filename, content);
//                 }
//             } else {
//                 cout << "Error: updatedata command requires a filename and content." << endl;
//             }
//         } else if (command == "snapshot") {
//             if (ss >> filename) {
//                 getline(ss >> ws, content); // Use 'content' for the message.
//                 if (content.empty()) {
//                     cout << "Error: snapshot command requires a message." << endl;
//                 } else {
//                     snapshot(filename, content);
//                 }
//             } else {
//                 cout << "Error: snapshot command requires a filename and a message." << endl;
//             }
//         } else if (command == "exit") {
//             cout << "Exiting system. (Note: memory will leak with this global design)" << endl;
//             break; // Break the while loop to end the program.
//         } else if (!command.empty()) {
//             // Handle any command that isn't recognized.
//             cout << "Error: Unknown command '" << command << "'." << endl;
//         }
//     }

//     // This cleanup code is important to prevent memory leaks in your current design.
//     // for (auto const& pair : allfiles) {
//     //     // This only deletes the 'file' object. A complete solution would need
//     //     // a recursive function to delete all TreeNodes within each file.
//     //     delete pair.second;
//     // }

//     return 0;
// }

int main()
{
    string line;
    cout << "Time-Travelling File System Initialized." << endl;
    cout << "Commands: createfile, readfile, insertdata, updatedata, snapshot, history, recentfiles [num], biggesttrees [num], exit" << endl;

    while (true)
    {
        cout << "> ";
        if (!getline(cin, line))
            break;

        stringstream ss(line);
        string command, filename, content;
        // int num;
        ss >> command;

        if (command == "CREATE" || command == "create")
        {
            if (!(ss >> filename))
            {
                cout << "Error: No filename provided for CREATE command." << endl;
            }
            else
            {
                createfile(filename);
            }
        }
        else if (command == "READ" || command == "read")
        {
            if (!(ss >> filename))
            {
                cout << "Error: No filename provided for  command." << endl;
            }
            else
            {
                readfile(filename);
            }
        }
        else if (command == "rollback"||command == "ROLLBACK")
        {

            if (!(ss >> filename))
            {
                cout << "Error: No filename provided for readfile command." << endl;
            }
            else
            {
               
                int version_ID;
                if (ss >> version_ID)
                {
                    rollback(filename, version_ID);
                }
                else
                {
                    rollback(filename);
                }
            }
        }

        else if (command == "history"||command == "HISTORY")
        {
            ss >> filename;
            history(filename);
        }
        else if (command == "insert"||command == "INSERT")
        {
            ss >> filename;
            getline(ss >> ws, content);
            insertdata(filename, content);
        }
        else if (command == "update"||command == "UPDATE")
        {
            ss >> filename;
            getline(ss >> ws, content);
            updatedata(filename, content);
        }
        else if (command == "snapshot"||command == "SNAPSHOT")
        {
            ss >> filename;
            getline(ss >> ws, content);
            snapshot(filename, content);
            // } else if (command == "recentfiles") {
            //     if (ss >> num) { listRecentFiles(num); }

            // } else if (command == "biggesttrees") {
            // if (ss >> num) { listBiggestTrees(num); }
        }
        else if (command == "exit"||command == "EXIT")
        {
            break;
        }
        else if (!command.empty())
        {
            cout << "Error: Unknown command." << endl;
        }
    }

    // Manual memory cleanup to prevent leaks
    // for(auto const& pair : allfiles) {
    //     delete pair.second;
    // }
    return 0;
}

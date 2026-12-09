#pragma once

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <csignal>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fstream>
#include <sstream>
using namespace std;

// ============================================================
//  WebServer.h
//  A very small web server (only for this computer).
//  It does 3 things:
//     GET  /            -> sends the web page (file index.html)
//     POST /run?menu=N  -> gives the typed values to our matrix
//                          toolkit and sends back what it printed
//     POST /quit        -> stops the server
//  It opens the browser automatically when it starts.
// ============================================================

// Convert a number to text (works in every C++ version)
inline string numberToText(long number)
{
    ostringstream stream;
    stream << number;
    return stream.str();
}

// Read the whole file index.html (the web page).
// Returns an empty text if the file cannot be opened.
inline string readPageFile()
{
    ifstream file("index.html", ios::in | ios::binary);

    if (!file)
    {
        return "";
    }

    ostringstream content;
    content << file.rdbuf();
    return content.str();
}

class WebServer
{
private:
    int serverSocket;
    int port;
    bool running;

    // Function given by main.cpp: runs one toolkit menu and
    // returns everything that the menu printed
    string (*handler)(int, const string&);

    // ----- Read one request from the browser -----
    bool readRequest(int client, string& method, string& path, string& body)
    {
        string data;
        char buffer[4096];

        // Read until the end of the headers
        while (data.find("\r\n\r\n") == string::npos)
        {
            ssize_t n = recv(client, buffer, sizeof(buffer), 0);

            if (n <= 0 || data.size() > 1000000)
            {
                return false;
            }

            data.append(buffer, n);
        }

        size_t headerEnd = data.find("\r\n\r\n");

        // First line looks like:  POST /run?menu=1 HTTP/1.1
        string firstLine = data.substr(0, data.find("\r\n"));
        size_t space1 = firstLine.find(' ');
        size_t space2 = firstLine.find(' ', space1 + 1);

        if (space1 == string::npos || space2 == string::npos)
        {
            return false;
        }

        method = firstLine.substr(0, space1);
        path = firstLine.substr(space1 + 1, space2 - space1 - 1);

        // Find the size of the body (Content-Length)
        string headers = data.substr(0, headerEnd);

        for (size_t i = 0; i < headers.size(); i++)
        {
            headers[i] = tolower((unsigned char)headers[i]);
        }

        size_t contentLength = 0;
        size_t pos = headers.find("content-length:");

        if (pos != string::npos)
        {
            contentLength = atoi(headers.c_str() + pos + 15);
        }

        // Read the body
        body = data.substr(headerEnd + 4);

        while (body.size() < contentLength)
        {
            ssize_t n = recv(client, buffer, sizeof(buffer), 0);

            if (n <= 0)
            {
                return false;
            }

            body.append(buffer, n);
        }

        return true;
    }

    // ----- Send an answer to the browser -----
    void sendResponse(int client, int status, const string& type,
                      const string& content)
    {
        string text;

        if (status == 200)
        {
            text = "OK";
        }
        else
        {
            text = "Not Found";
        }

        string response = "HTTP/1.1 " + numberToText(status) + " " + text + "\r\n";
        response += "Content-Type: " + type + "; charset=utf-8\r\n";
        response += "Content-Length: " + numberToText(content.size()) + "\r\n";
        response += "Cache-Control: no-store\r\n";
        response += "Connection: close\r\n\r\n";
        response += content;

        size_t sent = 0;

        while (sent < response.size())
        {
            ssize_t n = send(client, response.c_str() + sent,
                             response.size() - sent, 0);

            if (n <= 0)
            {
                break;
            }

            sent += n;
        }
    }

    // ----- Decide what to do with one request -----
    void handleClient(int client)
    {
        string method, path, body;

        if (!readRequest(client, method, path, body))
        {
            return;
        }

        if (method == "GET" && (path == "/" || path == "/index.html"))
        {
            string page = readPageFile();

            if (page.empty())
            {
                sendResponse(client, 404, "text/plain",
                             "index.html was not found. Run the program from the project folder.");
            }
            else
            {
                sendResponse(client, 200, "text/html", page);
            }
        }
        else if (method == "POST" && path.compare(0, 9, "/run?menu") == 0)
        {
            // path is "/run?menu=N"
            int menu = atoi(path.c_str() + 10);
            string output = handler(menu, body);
            sendResponse(client, 200, "text/plain", output);
        }
        else if (method == "POST" && path == "/quit")
        {
            sendResponse(client, 200, "text/plain", "bye");
            running = false;
        }
        else
        {
            sendResponse(client, 404, "text/plain", "Not found");
        }
    }

public:

    WebServer(string (*h)(int, const string&))
    {
        handler = h;
        serverSocket = -1;
        port = 8080;
        running = false;
    }

    // Create the server (tries ports 8080 to 8090)
    bool start()
    {
        signal(SIGPIPE, SIG_IGN);

        serverSocket = socket(AF_INET, SOCK_STREAM, 0);

        if (serverSocket < 0)
        {
            return false;
        }

        int yes = 1;
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

        sockaddr_in address;
        memset(&address, 0, sizeof(address));
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // this computer only

        bool bound = false;

        for (int p = 8080; p <= 8090; p++)
        {
            address.sin_port = htons(p);

            if (::bind(serverSocket, (sockaddr*)&address, sizeof(address)) == 0)
            {
                port = p;
                bound = true;
                break;
            }
        }

        if (!bound || listen(serverSocket, 8) != 0)
        {
            close(serverSocket);
            return false;
        }

        return true;
    }

    // Open the browser and answer requests until /quit
    void run()
    {
        string url = "http://localhost:" + numberToText(port);

        cout << "\nGraphical interface is running at " << url << endl;
        cout << "The browser opens automatically.\n";
        cout << "Click \"Close program\" on the page (or press Ctrl+C) to stop.\n";

#ifdef __APPLE__
        string command = "open " + url + " > /dev/null 2>&1";
#else
        string command = "xdg-open " + url + " > /dev/null 2>&1";
#endif
        system(command.c_str());

        running = true;

        while (running)
        {
            int client = accept(serverSocket, NULL, NULL);

            if (client < 0)
            {
                continue;
            }

            // Do not wait forever for a silent connection
            timeval timeout;
            timeout.tv_sec = 0;
            timeout.tv_usec = 500000;
            setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

            handleClient(client);
            close(client);
        }

        close(serverSocket);
        cout << "\nGraphical interface closed.\n";
    }
};

// Start the web interface (called from main.cpp)
inline void runWebServer(string (*handler)(int, const string&))
{
    // The web page file must be in the folder where the program is started
    if (readPageFile().empty())
    {
        cout << "\nCould not find the file index.html!\n";
        cout << "Put index.html in the same folder and run the program from that folder.\n";
        return;
    }

    WebServer server(handler);

    if (!server.start())
    {
        cout << "\nCould not start the graphical interface!\n";
        return;
    }

    server.run();
}

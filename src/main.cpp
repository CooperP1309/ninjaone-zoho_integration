#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
#include <shellapi.h>
#include <nlohmann/json.hpp>

// src libs
#include "client_credentials.h"
#include "access_token.h"
#include "api_caller.h"

using json = nlohmann::json;

Client_credentials client_credentials;

int main() {

    if (init_client_credentials() != 0) {
        std::cerr << "Failed to initialize client credentials." << std::endl;
        return 1;
    }

    std::cout << "[MAIN] Using client app credentials..." << std::endl << std::endl; 
    std::cout << "\tClient ID: " << client_credentials.client_id << std::endl;
    std::cout << "\tClient Secret: " << client_credentials.client_secret << std::endl;
    std::cout << "\tScope: " << client_credentials.scope << std::endl;
    std::cout << "\tHost: " << client_credentials.host << std::endl << std::endl;

    char* access_token = (char*)malloc(BUFFER_SIZE);
    access_token[0] = '\n';

    if (get_access_token(access_token)) {
        return 0;
    }

    std::cout << "[MAIN] Access Token: " << access_token << std::endl << std::endl;

    /*--- GETTING NUC DETAILS ---*/
    std::string result_buffer;
    call_api("/v2/device/2", access_token, result_buffer);

    json response_json = json::parse(result_buffer);
    std::cout << std::endl << "[MAIN] FETCHED DETAILS FOR THE NUC: " << std::endl << response_json.dump(4) << std::endl << std::endl;


    /*--- GETTING OFFLINE DEVICES ---*/
    std::string result_buffer1;
    call_api("/v2/devices", access_token, result_buffer1);

    json response_json1 = json::parse(result_buffer1);    
    std::cout << std::endl << "[MAIN] FETCHED ALL OFFLINE DEVICE NAMES:" << std::endl <<  std::endl;

    for (int i = 0; i < response_json1.size(); i++) {
        if (response_json1[i].value("offline", false)){
            
            if (!response_json1[i]["displayName"].empty()) {
                std::cout << "Device Name: " << response_json1[i]["displayName"] << std::endl;
            }
        }
    }

    free(access_token);

    return 0;
}
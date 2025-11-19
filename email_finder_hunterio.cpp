/*
 * James Palmer
 * 2/15/2025
 * Test file for finding emails based on domain
 */

#include <iostream>
#include <string>
#include <fstream>
#include <cpprest/http_client.h>
#include <cpprest/json.h>

const std::string EMAIL_DOMAIN = "una.edu";

void extractEmails(const web::json::value& data) {
    if (data.has_field(U("data")) && data.at(U("data")).has_field(U("emails"))) {
        auto emails = data.at(U("data")).at(U("emails")).as_array();
        for (const auto& email : emails) {
            if (email.has_field(U("value"))) {
                std::cout << email.at(U("value")).as_string() << std::endl;
            }
        }
    }
}

int main(void){
    bool success = false;
    std::ifstream key_file("hunterio_key.txt");
    std::string api_key;
    std::getline(key_file, api_key);
    // std::cout << api_key << std::endl;
    int limit = 50;
    for (int i = 0; i < limit; i+=10){
        std::string request_url = "https://api.hunter.io/v2/domain-search?domain="
                                + EMAIL_DOMAIN + "&api_key=" + api_key + 
                                "&limit=" + std::to_string(limit) + "&offset="
                                + std::to_string(i);
        std::cout << request_url << "\n\n" << std::endl;
        web::http::client::http_client client(request_url);

	try {
		web::http::http_response response = 
                    client.request(web::http::methods::GET).get();

		if (response.status_code() == web::http::status_codes::OK) {
			web::json::value json_response =
                            response.extract_json().get();
			// std::cout << "API Response: \n" << 
                        //            json_response.serialize() << std::endl;
                        extractEmails(json_response);
                }

		else {
			std::cerr << "API Error: HTTP Status " << 
                                    response.status_code() << std::endl;
		}
	}

	catch (const std::exception& e) {
		std::cerr << "Request failed: " << e.what() << std::endl;
	}
    }

    return 0;
}

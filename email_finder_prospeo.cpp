#include <iostream>
#include <fstream>
#include <cpprest/http_client.h>
#include <cpprest/filestream.h>
#include <cpprest/json.h>

using namespace web;
using namespace web::http;
using namespace web::http::client;
using namespace concurrency::streams;

const std::string API_URL = "https://api.prospeo.io/domain-search";

void findEmails(const std::string& domain) {
    std::ifstream key_file("prospeo_key.txt");
    std::ofstream email_file("email_list.txt");
    std::string api_key;
    std::getline(key_file, api_key);
    std::string complete_list = "";
    try {
        // Create HTTP client
        http_client client(U(API_URL));

        json::value requestBody;
        requestBody[U("company")] = json::value::string(domain);
        requestBody[U("limit")] = json::value::number(50);

        // Set headers
        http_request request(methods::POST);
        request.headers().add(U("Content-Type"), U("application/json"));
        request.headers().add(U("X-KEY"), U(api_key));
        request.set_body(requestBody);

        // Send request and process response
        client.request(request).then([](http_response response) {
            std::cout << "Response Status: " << response.status_code() 
                        << " - " << response.reason_phrase() << std::endl;
            return response.extract_json();
        }).then([&email_file, &complete_list](json::value jsonResponse) {
            // std::cout << "Full JSON Response:\n" << jsonResponse.serialize() 
            //            << "\n";

            // Navigate to response.email_list
            if (jsonResponse.has_field(U("response"))) {
                auto responseObject = jsonResponse[U("response")];

                if (responseObject.has_field(U("email_list"))) {
                    auto emailList = responseObject[U("email_list")].as_array();
                    
                    // std::cout << "Found Emails:\n";
                    for (const auto& emailObj : emailList) {
                        // std::cout << "- " 
                        //             << emailObj.at(U("email")).as_string() 
                        //             << std::endl;
                        complete_list += emailObj.at(U("email")).as_string()
                                            + "\n";
                    }
                    email_file << complete_list;
                } else {
                    std::cout << "No 'email_list' found in response.\n";
                }
            } else {
                std::cout << "No 'response' field found in API response.\n";
            }
        }).wait();
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    key_file.close();
    email_file.close();
}

int main(int argc, char* argv[]) {
    std::string domain = argv[1];
    findEmails(domain);
    
    return 0;
}

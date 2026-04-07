//
// Created by Santiago Hurtado on 23.09.23.
//
#include <iostream>
#include "person.pb.h"  // Generated header file from the .proto file

int main() {
    // Create a Person message
    Person person;
    person.set_name("John Doe");
    person.set_age(30);

    // Serialize the Person message to a string
    std::string serializedData;
    person.SerializeToString(&serializedData);

    // Deserialize the string back into a Person message
    Person deserializedPerson;
    deserializedPerson.ParseFromString(serializedData);

    // Display the deserialized data
    std::cout << "Name: " << deserializedPerson.name() << std::endl;
    std::cout << "Age: " << deserializedPerson.age() << std::endl;

    return 0;
}

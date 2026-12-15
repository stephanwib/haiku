
#include <iostream>

#include <Entry.h>
#include <Path.h>
#include <String.h>

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "Usage: " << argv[0]
                  << " <Path>" << std::endl;
        return 1;
    }

    BEntry entry(argv[1]);

    if (entry.InitCheck() != B_OK) {
        std::cerr << "Error creating BEntry objekt."
                  << std::endl;
        return 1;
    }

    const char* name = entry.Name();

    BPath path;
    status_t status = entry.GetPath(&path);

    if (status != B_OK) {
        std::cerr << "Error obtaining path."
                  << std::endl;
        return 1;
    }

    std::cout << "Name: " << name << std::endl;
    std::cout << "Pfad: " << path.Path() << std::endl;

    return 0;
}

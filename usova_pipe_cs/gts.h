#include <set>
#include <unordered_map>
#include <vector>
#include "Pipe.h"
#include "CS.h"

class GTS {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CS> stations;

    void resetNextId();
    static bool linksCorrect(const std::unordered_map<int, Pipe>& newPipes,
        const std::unordered_map<int, CS>& newStations);

    std::set<int> filterPipes() const;
    std::set<int> filterCS() const;

    void removePipe(int id);    
    bool topologicalSort(std::vector<int>& order) const;

public:
    void addPipe();
    void addCS();
    void printAll() const;
    void editPipe();
    void editCS();
    void deletePipe();
    void deleteCS();
    void searchPipes() const;
    void searchCS() const;
    void batchEditPipes();
    void save() const;
    void load();
    void connect();             
    void disconnect();
    void printTopologicalSort() const;
};
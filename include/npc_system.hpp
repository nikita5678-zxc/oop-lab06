#pragma once

#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <cmath>

class Visitor;
class Observer;

class NPC {
protected:
    std::string name;
    int x, y;
    bool alive = true;

public:
    NPC(const std::string& n, int x_, int y_) : name(n), x(x_), y(y_) {}
    virtual ~NPC() = default;

    virtual void accept(Visitor& visitor) = 0;
    virtual bool fight(std::shared_ptr<NPC> other) = 0;

    [[nodiscard]] std::string getType() const { return typeid(*this).name(); }
    [[nodiscard]] const std::string& getName() const { return name; }
    [[nodiscard]] int getX() const { return x; }
    [[nodiscard]] int getY() const { return y; }
    [[nodiscard]] bool isAlive() const { return alive; }
    void kill() { alive = false; }

    virtual void save(std::ofstream& os) const = 0;
    static std::shared_ptr<NPC> load(std::ifstream& is);
};

class Bear : public NPC {
public:
    Bear(const std::string& n, int x, int y) : NPC(n, x, y) {}
    void accept(Visitor& visitor) override;
    bool fight(std::shared_ptr<NPC> other) override;
    void save(std::ofstream& os) const override;
};

class Duck : public NPC {
public:
    Duck(const std::string& n, int x, int y) : NPC(n, x, y) {}
    void accept(Visitor& visitor) override;
    bool fight(std::shared_ptr<NPC> other) override;
    void save(std::ofstream& os) const override;
};

class Desman : public NPC {
public:
    Desman(const std::string& n, int x, int y) : NPC(n, x, y) {}
    void accept(Visitor& visitor) override;
    bool fight(std::shared_ptr<NPC> other) override;
    void save(std::ofstream& os) const override;
};

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Bear& bear) = 0;
    virtual void visit(Duck& duck) = 0;
    virtual void visit(Desman& desman) = 0;
};

class BattleVisitor : public Visitor {
    std::shared_ptr<NPC> attacker;
    std::vector<std::shared_ptr<NPC>>& npcs;
    double range;

public:
    BattleVisitor(std::shared_ptr<NPC> a, std::vector<std::shared_ptr<NPC>>& list, double r)
        : attacker(a), npcs(list), range(r) {}

    void visit(Bear& target) override;
    void visit(Duck& target) override;
    void visit(Desman& target) override;

private:
    double distance(const NPC& a, const NPC& b) const {
        return std::hypot(a.getX() - b.getX(), a.getY() - b.getY());
    }
};

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onKill(const std::string& killer, const std::string& victim) = 0;
};

class ConsoleObserver : public Observer {
public:
    void onKill(const std::string& killer, const std::string& victim) override;
};

class FileObserver : public Observer {
    std::ofstream logFile;
public:
    FileObserver(const std::string& filename = "log.txt");
    ~FileObserver();
    void onKill(const std::string& killer, const std::string& victim) override;
};

class Dungeon {
    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<Observer>> observers;

public:
    bool addNPC(std::shared_ptr<NPC> npc);
    void print() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);
    void battle(double range);
    void addObserver(std::shared_ptr<Observer> obs);
    void notifyKill(const std::string& killer, const std::string& victim);
};
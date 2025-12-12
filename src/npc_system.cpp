#include "../include/npc_system.hpp"
#include <iostream>
#include <stdexcept>
#include <algorithm>

std::shared_ptr<NPC> NPC::load(std::ifstream& is) {
    std::string type, name;
    int x, y;
    is >> type >> name >> x >> y;
    if (!is) return nullptr;

    if (type == "Bear") return std::make_shared<Bear>(name, x, y);
    if (type == "Duck") return std::make_shared<Duck>(name, x, y);
    if (type == "Desman") return std::make_shared<Desman>(name, x, y);
    throw std::runtime_error("Unknown NPC type: " + type);
}

void Bear::accept(Visitor& visitor) {
    visitor.visit(*this);
}

bool Bear::fight(std::shared_ptr<NPC> other) {
    if (!other || !other->isAlive()) return false;
    if (dynamic_cast<Duck*>(other.get())) {
        other->kill();
        return true;
    }
    if (dynamic_cast<Desman*>(other.get())) {
        other->kill();
        return true;
    }
    if (dynamic_cast<Bear*>(other.get())) {
        kill();
        other->kill();
        return true;
    }
    return false;
}

void Bear::save(std::ofstream& os) const {
    os << "Bear " << name << " " << x << " " << y << "\n";
}

void Duck::accept(Visitor& visitor) {
    visitor.visit(*this);
}

bool Duck::fight(std::shared_ptr<NPC> other) {
    if (!other || !other->isAlive()) return false;
    return false;
}

void Duck::save(std::ofstream& os) const {
    os << "Duck " << name << " " << x << " " << y << "\n";
}

void Desman::accept(Visitor& visitor) {
    visitor.visit(*this);
}

bool Desman::fight(std::shared_ptr<NPC> other) {
    if (!other || !other->isAlive()) return false;
    if (dynamic_cast<Bear*>(other.get())) {
        other->kill();
        return true;
    }
    return false;
}

void Desman::save(std::ofstream& os) const {
    os << "Desman " << name << " " << x << " " << y << "\n";
}

void BattleVisitor::visit(Bear& target) {
    if (!attacker || !attacker->isAlive() || !target.isAlive()) return;
    if (distance(*attacker, target) <= range) {
        auto sharedTarget = std::shared_ptr<NPC>(&target, [](NPC*){});
        if (attacker->fight(sharedTarget)) {
        }
    }
}

void BattleVisitor::visit(Duck& target) {
    if (!attacker || !attacker->isAlive() || !target.isAlive()) return;
    if (distance(*attacker, target) <= range) {
        auto sharedTarget = std::shared_ptr<NPC>(&target, [](NPC*){});
        if (attacker->fight(sharedTarget)) {
        }
    }
}

void BattleVisitor::visit(Desman& target) {
    if (!attacker || !attacker->isAlive() || !target.isAlive()) return;
    if (distance(*attacker, target) <= range) {
        auto sharedTarget = std::shared_ptr<NPC>(&target, [](NPC*){});
        if (attacker->fight(sharedTarget)) {
        }
    }
}

void ConsoleObserver::onKill(const std::string& killer, const std::string& victim) {
    std::cout << "[KILL] " << killer << " killed " << victim << std::endl;
}

FileObserver::FileObserver(const std::string& filename)
    : logFile(filename, std::ios::app) {
    if (!logFile.is_open()) {
        throw std::runtime_error("Cannot open log file: " + filename);
    }
}

FileObserver::~FileObserver() {
    if (logFile.is_open()) logFile.close();
}

void FileObserver::onKill(const std::string& killer, const std::string& victim) {
    logFile << "[KILL] " << killer << " killed " << victim << std::endl;
}

bool Dungeon::addNPC(std::shared_ptr<NPC> npc) {
    if (!npc) return false;
    npcs.push_back(npc);
    return true;
}

void Dungeon::print() const {
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            std::cout << "[" << npc->getType() << "] "
                      << npc->getName() << " @ (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
    }
}

void Dungeon::save(const std::string& filename) const {
    std::ofstream os(filename);
    if (!os) throw std::runtime_error("Cannot write to file: " + filename);
    for (const auto& npc : npcs) {
        npc->save(os);
    }
}

void Dungeon::load(const std::string& filename) {
    std::ifstream is(filename);
    if (!is) throw std::runtime_error("Cannot read from file: " + filename);

    npcs.clear();
    while (is.peek() != EOF) {
        auto npc = NPC::load(is);
        if (npc) npcs.push_back(npc);
    }
}

void Dungeon::addObserver(std::shared_ptr<Observer> obs) {
    observers.push_back(obs);
}

void Dungeon::notifyKill(const std::string& killer, const std::string& victim) {
    for (auto& obs : observers) {
        obs->onKill(killer, victim);
    }
}

void Dungeon::battle(double range) {
    for (size_t i = 0; i < npcs.size(); ++i) {
        if (!npcs[i]->isAlive()) continue;
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            if (!npcs[j]->isAlive()) continue;

            double dist = std::hypot(npcs[i]->getX() - npcs[j]->getX(),
                                     npcs[i]->getY() - npcs[j]->getY());

            if (dist <= range) {
                bool result_i = npcs[i]->fight(npcs[j]);
                bool result_j = npcs[j]->fight(npcs[i]);

                if (result_i && npcs[j]->isAlive()) {
                    notifyKill(npcs[i]->getName(), npcs[j]->getName());
                    npcs[j]->kill();
                }
                if (result_j && npcs[i]->isAlive()) {
                    notifyKill(npcs[j]->getName(), npcs[i]->getName());
                    npcs[i]->kill();
                }
                if (result_i && result_j) {
                    notifyKill(npcs[i]->getName(), npcs[j]->getName());
                    notifyKill(npcs[j]->getName(), npcs[i]->getName());
                }
            }
        }
    }
}
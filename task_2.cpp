#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;

class LivingBeing {
protected:
    string name;
    double weight;
    double nutritionPerKg;
    bool alive;

public:
    LivingBeing(string n, double w, double nkg)
        : name(n), weight(w), nutritionPerKg(nkg), alive(true) {
    }

    virtual ~LivingBeing() {}

    virtual void act(vector<LivingBeing*>& world) = 0;
    virtual string getType() const = 0;

    string getName() const {
        return name;
    }

    double getWeight() const {
        return weight;
    }

    double getNutritionPerKg() const {
        return nutritionPerKg;
    }

    bool isAlive() const {
        return alive;
    }

    void die() {
        alive = false;
    }

    double getFoodValue() const {
        return weight * nutritionPerKg;
    }

    void addWeight(double value) {
        weight += value;
    }

    void print() const {
        cout << getType() << " \"" << name << "\" | масса: " << weight
             << " | питательность: " << nutritionPerKg
             << " | состояние: " << (alive ? "жив" : "мертв") << endl;
    }
};

class Plant : public LivingBeing {
public:
    Plant(string n, double w, double nkg) : LivingBeing(n, w, nkg) {}
};

class OrdinaryPlant : public Plant {
public:
    OrdinaryPlant(string n, double w, double nkg)
        : Plant(n, w, nkg) {
    }

    string getType() const override {
        return "Обычное растение";
    }

    void act(vector<LivingBeing*>& world) override {
        if (!alive) return;
        weight += 1.0;
        cout << getType() << " \"" << name << "\" растет. Новая масса: " << weight << endl;
    }
};

class CarnivorousPlant : public Plant {
public:
    CarnivorousPlant(string n, double w, double nkg)
        : Plant(n, w, nkg) {
    }

    string getType() const override {
        return "Плотоядное растение";
    }

    void act(vector<LivingBeing*>& world) override {
        if (!alive) return;

        bool ate = false;
        for (size_t i = 0; i < world.size(); ++i) {
            if (world[i] == this) continue;
            if (!world[i]->isAlive()) continue;

            if (world[i]->getWeight() < this->weight * 0.5) {
                cout << getType() << " \"" << name << "\" съело "
                     << world[i]->getType() << " \"" << world[i]->getName() << "\"" << endl;
                addWeight(world[i]->getFoodValue() * 0.1);
                world[i]->die();
                ate = true;
                break;
            }
        }

        if (!ate) {
            weight += 0.5;
            cout << getType() << " \"" << name << "\" не нашло добычу и просто выросло. Масса: "
                 << weight << endl;
        }
    }
};

class Dinosaur : public LivingBeing {
public:
    Dinosaur(string n, double w, double nkg)
        : LivingBeing(n, w, nkg) {
    }
};

class HerbivorousDinosaur : public Dinosaur {
public:
    HerbivorousDinosaur(string n, double w, double nkg)
        : Dinosaur(n, w, nkg) {
    }

    string getType() const override {
        return "Травоядный динозавр";
    }

    void act(vector<LivingBeing*>& world) override {
        if (!alive) return;

        for (size_t i = 0; i < world.size(); ++i) {
            if (!world[i]->isAlive()) continue;
            if (world[i] == this) continue;

            Plant* plant = dynamic_cast<Plant*>(world[i]);
            if (plant) {
                cout << getType() << " \"" << name << "\" съел "
                     << world[i]->getType() << " \"" << world[i]->getName() << "\"" << endl;
                addWeight(world[i]->getFoodValue() * 0.15);
                world[i]->die();
                return;
            }
        }

        weight -= 1.0;
        cout << getType() << " \"" << name << "\" не нашел еду и похудел. Масса: " << weight << endl;
        if (weight <= 0) alive = false;
    }
};

class CarnivorousDinosaur : public Dinosaur {
public:
    CarnivorousDinosaur(string n, double w, double nkg)
        : Dinosaur(n, w, nkg) {
    }

    string getType() const override {
        return "Плотоядный динозавр";
    }

    void act(vector<LivingBeing*>& world) override {
        if (!alive) return;

        for (size_t i = 0; i < world.size(); ++i) {
            if (!world[i]->isAlive()) continue;
            if (world[i] == this) continue;

            Dinosaur* dino = dynamic_cast<Dinosaur*>(world[i]);
            if (dino && world[i]->getWeight() < this->weight) {
                cout << getType() << " \"" << name << "\" съел "
                     << world[i]->getType() << " \"" << world[i]->getName() << "\"" << endl;
                addWeight(world[i]->getFoodValue() * 0.2);
                world[i]->die();
                return;
            }
        }

        weight -= 1.5;
        cout << getType() << " \"" << name << "\" не нашел добычу и похудел. Масса: " << weight << endl;
        if (weight <= 0) alive = false;
    }
};

class OmnivorousDinosaur : public Dinosaur {
public:
    OmnivorousDinosaur(string n, double w, double nkg)
        : Dinosaur(n, w, nkg) {
    }

    string getType() const override {
        return "Всеядный динозавр";
    }

    void act(vector<LivingBeing*>& world) override {
        if (!alive) return;

        for (size_t i = 0; i < world.size(); ++i) {
            if (!world[i]->isAlive()) continue;
            if (world[i] == this) continue;

            if (world[i]->getWeight() < this->weight * 0.8) {
                cout << getType() << " \"" << name << "\" съел "
                     << world[i]->getType() << " \"" << world[i]->getName() << "\"" << endl;
                addWeight(world[i]->getFoodValue() * 0.17);
                world[i]->die();
                return;
            }
        }

        weight -= 1.2;
        cout << getType() << " \"" << name << "\" не нашел еду и похудел. Масса: " << weight << endl;
        if (weight <= 0) alive = false;
    }
};

void printWorld(const vector<LivingBeing*>& world) {
    cout << "\n--- Состояние плато ---\n";
    for (size_t i = 0; i < world.size(); ++i) {
        world[i]->print();
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "");

    vector<LivingBeing*> world;

    world.push_back(new OrdinaryPlant("Папоротник", 10, 2));
    world.push_back(new OrdinaryPlant("Хвощ", 8, 1.5));
    world.push_back(new CarnivorousPlant("Ловушка", 15, 3));
    world.push_back(new HerbivorousDinosaur("Трицератопс", 120, 4));
    world.push_back(new CarnivorousDinosaur("Велоцираптор", 70, 5));
    world.push_back(new OmnivorousDinosaur("Овираптор", 90, 4.5));

    printWorld(world);

    int steps = 5;

    for (int day = 1; day <= steps; ++day) {
        cout << "\n========== День " << day << " ==========\n";
        for (size_t i = 0; i < world.size(); ++i) {
            if (world[i]->isAlive()) {
                world[i]->act(world);
            }
        }
        printWorld(world);
    }

    for (size_t i = 0; i < world.size(); ++i) {
        delete world[i];
    }

    return 0;
}
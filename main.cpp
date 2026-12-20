#include <iostream>
#include <string>
#include <algorithm> // min() si max()
using namespace std;


enum class FoodType { fordogs, forbirds, forcats };

class Food {
private:

    string name;
    FoodType type;

public:

    Food(string n, FoodType t) {
        name = n;
        type = t;
    }


    string getName() const {
        return name; }

    FoodType getType() const {
        return type; }

};


class Pet {
private:
    string name;
    int hunger;
    int boredom;

public:
    // Constructor
    Pet(string n, int h, int b) {
        name = n;
        hunger = min(100, max(0, h));
        boredom = min(100, max(0, b));
    }

    // Destructor virtual
    virtual ~Pet() = default;

    // Metoda virtuala
    virtual bool likesFood(FoodType type) const = 0;

    // Getteri
    string getName() const {
        return name;
    }

    int getHunger() const {
        return hunger;
    }

    int getBoredom() const {
        return boredom;
    }

    // Hranirea animalului
    bool feed(const Food& food) {
        if (!likesFood(food.getType())) {
            return false;
        }

        hunger = max(0, hunger - 25);
        return true;
    }

    // Joaca cu animalul
    int play(int time) {
        time = max(0, time);
        boredom = max(0, boredom - time);

        return boredom;
    }
};


class Dog : public Pet {
public:
    Dog(string n) : Pet(n, 100, 100) {
    }

    bool likesFood(FoodType type) const override {
        return type == FoodType::fordogs; }
};

class Cat : public Pet {
public:
    Cat(string n) : Pet(n, 80, 70) {
    }

    bool likesFood(FoodType type) const override {
        return type == FoodType::forcats; }
};

class Bird : public Pet {
public:
    Bird(string n) : Pet(n, 50, 60) {
    }

    bool likesFood(FoodType type) const override {
        return type == FoodType::forbirds; }
};

class Shelter{
private:
    Pet** pets;
    int nrPets;

public:
    // Constructor
    Shelter() {
        nrPets = 3;

        pets = new Pet*[nrPets];

        pets[0] = new Dog("Pizza");
        pets[1] = new Cat("Alpine");
        pets[2] = new Bird("Redwing");
    }

    // Destructor
    ~Shelter() {

        for (int i = 0; i < nrPets; i++) {
            delete pets[i];
        }

    delete[] pets;
    }

    // Returneaza numarul de animale
    int getSize() const {
        return nrPets;
    }

    // Returneaza un animal
    Pet* getPet(int index) const {
        if (index < 0 || index >= nrPets) {
            return nullptr;
        }

        return pets[index];
    }
};

void play(Pet* pet) {

    int time;

    cout << "Enter play time? ";
    cin >> time;

    if (time <= 0) {
        cout << "Invalid time!" << endl;
        return;
    }

    pet->play(time);

    cout << pet->getName() << " had fun!" << endl;
    cout << "New boredom level: "
         << pet->getBoredom() << endl;
}

void feed(Pet* pet) {

    int choice;

    cout << "\nChoose food:" << endl;
    cout << "1. Kibble" << endl;
    cout << "2. Seeds" << endl;
    cout << "3. Fish" << endl;

    cout << "Your choice: ";
    cin >> choice;

    Food food("Selected food", FoodType::fordogs);

    switch (choice) {

        case 1:
            food = Food("Kibble", FoodType::fordogs);
            break;

        case 2:
            food = Food("Seeds", FoodType::forbirds);
            break;

        case 3:
            food = Food("Fish", FoodType::forcats);
            break;

        default:
            cout << "Invalid food choice!" << endl;
            return;
    }

    if (pet->feed(food)) {
        cout << pet->getName()
            << " ate " << food.getName() << endl;
    }
    else {
        cout << pet->getName() << " doesn't like this food" << endl;
    }
    cout << "New hunger level: "
         << pet->getHunger() << endl;
}

void petMenu(Pet* pet) {

    int choice = -1;

    while (choice != 0) {

        cout << "\n=== " << pet->getName() << "'s MENU ===" << endl;

        cout << "1. Check pet status" << endl;
        cout << "2. Play with pet" << endl;
        cout << "3. Feed pet" << endl;
        cout << "0. Back" << endl;

        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:

            cout << "\nName: " << pet->getName() << endl;
                cout << "Hunger: " << pet->getHunger() << endl;
                cout << "Boredom: " << pet->getBoredom() << endl;
                break;

            case 2:
                play(pet);
                break;

            case 3:
                feed(pet);
                break;

            case 0:
                cout << "Returning to pet selection..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }
    }
}


// ETAPA 5. main() creeaza obiectele si afiseaza rezultatele in consola.
int main() {

    Shelter myPets;

    int choice = -1;

    while (choice != 0) {

        cout << "\n=== PET SIMULATOR ===" << endl;
        cout << "Select one of your pets:" << endl;

        for (int i = 0; i < myPets.getSize(); i++) {

            Pet* pet = myPets.getPet(i);

            cout << i + 1 << ". "
                 << pet->getName() << endl;
        }

        cout << "0. Exit" << endl;
        cout << "Your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
            case 2:
            case 3:
                petMenu(myPets.getPet(choice - 1));
                break;

            case 0:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}



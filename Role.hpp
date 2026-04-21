#ifndef ROLE_HPP
#define ROLE_HPP

#include <string>
#include <iostream>

namespace final {

    class Fighter;
    class Protector;
    class Caster;

    class Base {
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        std::string name;
        int health, attack;
        bool alive, defensive;
        inline static int aliveNumber = 0;
    public:
        Base(const std::string& name, int health, int attack)
            : name(name), health(health), attack(attack), alive(true), defensive(false) {
            aliveNumber++;
        }
        virtual ~Base() {}

        static int getAliveNumber() {
            return aliveNumber;
        }

        bool isAlive() {
            return alive;
        }

        bool isDefensive() {
            return defensive;
        }

        virtual void launch_attack(Base* target) = 0;
        virtual void defend(bool flag) = 0;
    };

    class Fighter : public Base {
    public:
        Fighter(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 3;
                attack += 2;
            } else {
                defensive = false;
            }
        }
    };

    class Protector : public Base {
    public:
        Protector(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 7;
                attack += 1;
            } else {
                defensive = false;
            }
        }
    };

    class Caster : public Base {
    public:
        Caster(const std::string& name, const int health, const int attack) : Base(name, health, attack) {}

        void launch_attack(Base* target) override;

        void defend(bool flag) override {
            if (flag) {
                defensive = true;
                health += 5;
            } else {
                defensive = false;
            }
        }
    };

    inline void Fighter::launch_attack(Base *target) {
        double multiplier = 1.0;
        if (dynamic_cast<Caster*>(target)) multiplier = 2.0;
        
        int damage = 0;
        if (!target->defensive) {
            damage = (int)(this->attack * multiplier);
        } else {
            damage = (int)(this->attack * multiplier) - target->attack;
            if (damage < 0) damage = 0;
            this->health -= target->attack;
        }
        target->health -= damage;
        
        if (target->health <= 0 && target->alive) {
            target->alive = false;
            Base::aliveNumber--;
            std::string targetRole;
            if (dynamic_cast<Fighter*>(target)) targetRole = "Fighter";
            else if (dynamic_cast<Protector*>(target)) targetRole = "Protector";
            else if (dynamic_cast<Caster*>(target)) targetRole = "Caster";
            std::cout << targetRole << " " << target->name << " is killed\n";
        }
        if (this->health <= 0 && this->alive) {
            this->alive = false;
            Base::aliveNumber--;
            std::cout << "Fighter " << this->name << " is killed\n";
        }
    }

    inline void Protector::launch_attack(Base *target) {
        double multiplier = 1.0;
        if (dynamic_cast<Fighter*>(target)) multiplier = 2.0;
        
        int damage = 0;
        if (!target->defensive) {
            damage = (int)(this->attack * multiplier);
        } else {
            damage = (int)(this->attack * multiplier) - target->attack;
            if (damage < 0) damage = 0;
            this->health -= target->attack;
        }
        target->health -= damage;
        
        if (target->health <= 0 && target->alive) {
            target->alive = false;
            Base::aliveNumber--;
            std::string targetRole;
            if (dynamic_cast<Fighter*>(target)) targetRole = "Fighter";
            else if (dynamic_cast<Protector*>(target)) targetRole = "Protector";
            else if (dynamic_cast<Caster*>(target)) targetRole = "Caster";
            std::cout << targetRole << " " << target->name << " is killed\n";
        }
        if (this->health <= 0 && this->alive) {
            this->alive = false;
            Base::aliveNumber--;
            std::cout << "Protector " << this->name << " is killed\n";
        }
    }

    inline void Caster::launch_attack(Base *target) {
        double multiplier = 1.0;
        if (dynamic_cast<Protector*>(target)) multiplier = 2.0;
        
        int damage = 0;
        if (!target->defensive) {
            damage = (int)(this->attack * multiplier);
        } else {
            damage = (int)(this->attack * multiplier) - target->attack;
            if (damage < 0) damage = 0;
        }
        target->health -= damage;
        
        if (target->health <= 0 && target->alive) {
            target->alive = false;
            Base::aliveNumber--;
            std::string targetRole;
            if (dynamic_cast<Fighter*>(target)) targetRole = "Fighter";
            else if (dynamic_cast<Protector*>(target)) targetRole = "Protector";
            else if (dynamic_cast<Caster*>(target)) targetRole = "Caster";
            std::cout << targetRole << " " << target->name << " is killed\n";
        }
        if (this->health <= 0 && this->alive) {
            this->alive = false;
            Base::aliveNumber--;
            std::cout << "Caster " << this->name << " is killed\n";
        }
    }
}

#endif

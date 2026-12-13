class Zombie {
public:
    string name;
    int health;
    int damage;

    void Attack(Player* player);
    void TakeDamage(int amount);
    bool IsAlive();
};

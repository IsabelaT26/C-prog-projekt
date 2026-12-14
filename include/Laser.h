class Laser: public Sprite{
    private:
    float speed = 4.0f;

    public:
    Laser(const Player& player);
    void update();


};
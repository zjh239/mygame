export module time;

export struct Time{
public:
    Time(){
        current_frame = 0;
        start_time=0.0;
        current_time=0.0;
    };
    ~Time(){};

    float start_time;
    float current_time;
    int current_frame;

private:
    const int FRAME_RATE=60;

};

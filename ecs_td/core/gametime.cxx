//gametime.cxx

export module core.gametime;

export struct GameTime{
    GameTime(int y, int m) : year(y), month(m){};

    int tick;  // 50 ticks in a day
    int day;   // 16 days in a month
    int month; // 12 months in a year
    int year;
    int total_days;
    int start_year;

    enum {
        days_in_month = 16,
        ticks_in_day = 50,
        months_in_year = 12,
    };

    void init(int year){
        tick = 0;
        day = 0;
        month = 0;
        total_days = 0;
        year = year;
    };

    int years_since_start() const {
        return year - start_year;
    };

    int absolute_day(bool since_start = false) const {
        int days = month * days_in_month + day;
        if (since_start)
            days += (days_in_month * months_in_year)/*192*/ * years_since_start();
        return days;
    };

    int absolute_tick(bool since_start = false) const {
        int ticks = absolute_day() * ticks_in_day + tick;
        if (since_start) {
            ticks += (ticks_in_day * days_in_month * months_in_year) /*9792*/ * years_since_start();
        }
        return ticks;
    };

    bool advance_tick(){
        if (++tick >= ticks_in_day) {
            tick = 0;
            return true;
        }
        return false;
    };

    bool advance_day(){
        total_days++;
        if (++day >= 16) {
            day = 0;
            return true;
        }
        return false;
    };

    bool advance_month(){
        if (++month >= 12) {
            month = 0;
            return true;
        }
        return false;
    };

    void advance_year(){
        ++year;
    };

private:
    const int FRAME_RATE=60;

};

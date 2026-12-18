
#define TURNRADIUS 90

constexpr Bearing RIGHT90 = {TURNRADIUS, -TURNRADIUS};
constexpr Bearing LEFT90 = {-TURNRADIUS, TURNRADIUS};


struct Bearing{
    double left;
    double right;

    Bearing operator-(const Bearing &other) const {
        return {left - other.left, right - other.right};
    }
    
    Bearing operator+(const Bearing &other) const {
        return {left + other.left, right + other.right};
    } 
};



int main(){



    return 0;
}


void turnRight(Bearing bearing){

    // Make current bearing be difference between left and right, greater encoder is positive, lesser encoder one is negative

    Bearing currentBearing;
    currentBearing.left = std::fmod(bearing.left, TURNRADIUS); 
    currentBearing.right = bearing.left % TURNRADIUS;

    Bearing turnBearing = RIGHT90 - currentBearing;

    if(turnBearing.left >= 0){
        // turn left wheel to to turn right
    } else{
        // turn left wheel to the left, so that we're aligned to the right at the end.
    }

    if(turnBearing.right <= 0){
        // turn left wheel to to turn right
    } else{
        // turn left wheel to the left, so that we're aligned to the right at the end.
    }
    
}   
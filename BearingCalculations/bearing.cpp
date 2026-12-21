
#include <iostream>
#include <math.h>

#define TURNRADIUS 90.0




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

constexpr Bearing RIGHT90 = {TURNRADIUS, -TURNRADIUS};
constexpr Bearing LEFT90 = {-TURNRADIUS, TURNRADIUS};

Bearing turnStraight(Bearing bearing);
void turnRight(Bearing bearing);
void improvedTurnRight(Bearing bearing);

int main(){

    Bearing testBearing = {-2, -90};

    improvedTurnRight(testBearing);

    return 0;
}

// calculate what the current bearing would be if it was straight, then calc where perfecet 90 would be by adding right90 bearing to it, then determine distance.



Bearing turnStraight(Bearing bearing){

    double leftAxis = -1.0;
    double rightAxis = 1.0;

    Bearing straight;

    straight.left = bearing.left - (bearing.left - bearing.right) / 2.0;
    straight.right = bearing.right + (bearing.left - bearing.right) / 2.0;

    Bearing distanceBearing = straight - bearing;

    if(distanceBearing.left > 0){
        leftAxis = 1.0;
    }

    if (distanceBearing.right < 0){
        rightAxis = -1.0;
    }

    Bearing currentBearing = bearing;



    while(1){
        
        if(abs(currentBearing.left - bearing.left) < abs(distanceBearing.left)){
            currentBearing.left += 1 * leftAxis;
        }

        if(abs(currentBearing.right - bearing.right) < abs(distanceBearing.right)){
            currentBearing.right += 1 * rightAxis;
        }
        
        if(abs(currentBearing.left - bearing.left) >= abs(distanceBearing.left) && abs(currentBearing.right - bearing.right) >= abs(distanceBearing.right)){
            break;
        }
    }

    std::cout << "Left Distance: " << currentBearing.left << "\nRight Distance: " << currentBearing.right << std::endl;

    return currentBearing;

}


void turnRight(Bearing bearing){

    // Turn to straight, then turn right.

    Bearing straightBearing = turnStraight(bearing);

    double leftAxis = 1.0;
    double rightAxis = -1.0;

    
    Bearing currentBearing = straightBearing;


    
    while(1){
        
        if(abs(currentBearing.left - straightBearing.left) < abs(RIGHT90.left)){
            currentBearing.left += 1 * leftAxis;
        }

        if(abs(currentBearing.right - straightBearing.right) < abs(RIGHT90.right)){
            currentBearing.right += 1 * rightAxis;
        }
        
        if(abs(currentBearing.left - straightBearing.left) >= RIGHT90.left && abs(currentBearing.right - straightBearing.right) >= RIGHT90.right){
            break;
        }
    }


    Bearing newBearing = currentBearing - RIGHT90;

    std::cout << "Left Distance: " << newBearing.left << "\nRight Distance: " << newBearing.right << std::endl;
    
}  

void improvedTurnRight(Bearing bearing){
    // Turn to straight, then turn right.

    double leftAxis = 1.0;
    double rightAxis = -1.0;

    Bearing straight;

    straight.left = bearing.left - (bearing.left - bearing.right) / 2.0;
    straight.right = bearing.right + (bearing.left - bearing.right) / 2.0;

    Bearing next90 = straight + RIGHT90;

    Bearing turnDistance = next90 - bearing;

    Bearing currentBearing = bearing;
    
    while(1){
        
        if(abs(currentBearing.left - bearing.left) < abs(turnDistance.left)){
            currentBearing.left += 1 * leftAxis;
        }

        if(abs(currentBearing.right - bearing.right) < abs(turnDistance.right)){
            currentBearing.right += 1 * rightAxis;
        }
        
        if(abs(currentBearing.left - bearing.left) >= turnDistance.left && abs(currentBearing.right - bearing.right) >= turnDistance.right){
            break;
        }
    }


    Bearing newBearing = currentBearing - turnDistance;

    std::cout << "Left Distance: " << newBearing.left << "\nRight Distance: " << newBearing.right << std::endl;
    

}

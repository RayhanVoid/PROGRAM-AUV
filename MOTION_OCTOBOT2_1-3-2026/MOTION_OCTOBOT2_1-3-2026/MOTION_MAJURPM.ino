void Maju_RPM(int setYAW){

MajuL = true;
MundurL = false;
KananL = false;
KiriL = false; 
 
Nyelam(SetpointNYELAM);

SetpointYAWERR = setYAW;

SetpointR = nilY + OutputYAWPPS;
SetpointL = nilY - OutputYAWPPS;



pidYAWPPS.Compute();
pidR.Compute();
pidL.Compute();


    speedR = 1500 + OutputR;
    speedL = 1500 + OutputL;
    speedR = constrain(speedR, 1500, 1700);
    speedL = constrain(speedL, 1500, 1700);
    thrusterR.writeMicroseconds(speedR);
    thrusterL.writeMicroseconds(speedL);
    

}


void STgeostat(){
	mass[0] = 1.99e30 ;	//SOLEIL
	staticpoint[0] = 1; 
	
	//TERRE
	mass[1] = 5.97e24 ;
	pos[1].x = 1.496e11; 
	vel[1].y = 2.98e4 ; 
	staticpoint[1] = 1;

	//un satellite géostationnaire
	mass[2] = 500; //UN SAT GEO
	pos[2].x = pos[1].x + 42.164e6; 
	vel[2].y = vel[1].y + 3.07311e3;
	staticpoint[2] = 1;
}

void STL(){

	mass[0] = 1.99e30 ;	//SOLEIL
	staticpoint[0] = 1; 
	
	//TERRE
	mass[1] = 5.97e24 ;
	pos[1].x = 1.496e11; 
	vel[1].y = 2.98e4 ; 
	staticpoint[1] = 1;

	//un satellite géostationnaire
	mass[2] = 7.342e22; //LUNE
	pos[2].x = pos[1].x + 3.84399e8;
	vel[2].y = vel[1].y + 1.022e3;
	staticpoint[2] = 1;
}

void Terresjumelles(){

	mass[0] = 1.99e30 ;	//SOLEIL
	staticpoint[0] = 1; 
	

	double v = 300; //200, 400 : instable 450 : stable après un tour  800 : équilibre  
	//TERRE
	mass[1] = 5.97e24 ;
	pos[1].x = 1.496e11; 
	pos[1].z = 5e8;
	vel[1].y = 2.98e4 ; 
	vel[1].x = v;
	staticpoint[1] = 1;

	//La terre "jumelle"
	mass[2] = 5.97e24 ;
	pos[2].x = 1.496e11; 
	pos[2].z = -5e8;
	vel[2].y = 2.98e4 ; 
	vel[2].x = -v;
	staticpoint[2] = 1; 
}

void TroisLunes(){
	mass[0] = 1.99e30 ;	//SOLEIL
	staticpoint[0] = 1; 
	

	double v = 0 ;  //200, 400 : instable 450 : stable après un tour  800 : équilibre  
	//TERRE
	mass[1] = 5.97e24 ;
	pos[1].x = 1.496e11; 
	pos[1].y = 0.;
	pos[1].z = 0.;
	vel[1].y = 2.98e4 ; 
	//vel[1].x = v;
	staticpoint[1] = 1;

	//La lune "jumelle"
	mass[2] = 7e22 ;
	pos[2].x = 1.496e11; 
	pos[2].y = 4e8;
	vel[2].y = 2.98e4 ; 
	vel[2].x = 1e3;
	//vel[2].z = 1000;
	staticpoint[2] = 1; 

	mass[3] = 6e22 ;
	pos[3].x = 1.496e11; 
	pos[3].z = 5e8;
	vel[3].y = 2.98e4 ; 
	vel[3].x = 1e3;
	//vel[2].z = 1000;
	staticpoint[3] = 1; 

	std_init();
}

#include <stdio.h>
#include <stdlib.h>
#include <math.h> 

#define NPART 5
#define NTIME 200000
#define TMAX  365. //en jour bof...
#define SAMPLING 1

//les particules sont numérotées de 0 à N-1
//

typedef struct Vect {
	double x ;
	double y ;
	double z ;
} vect;

const double dt = 1800 ;  
const vect O = {0.0, 0.0, 0.0}; 
const double G = 6.67430e-11 ;

//j'utilise d'abord un modèle simple où on les coord seront déterminés juste à partir de l'instant n-1 
//
double mass[NPART] = {0};
vect pos[NPART] = {0};
vect vel[NPART]  = {0};
vect gravfield[NPART] = {0};

char staticpoint[NPART] = {0}; //permet de définir des points liés du système : points de l'espace de masse nulle, point maintenu en place par force extérieur

double energy = 0. ; 
vect total_momentum = {0};
double total_mass_sq = 0;

double new_energy = 0.;
double cinetique = 0. ; 

vect add( vect u, vect v){
	vect w;
	w.x = u.x + v.x ; w.y = u.y + v.y ; w.z = u.z + v.z ; 
	return w; 
}

vect sous(vect u, vect v) {
	vect w ;
	w.x = u.x - v.x ; w.y = u.y - v.y ; w.z = u.z - v.z ; 
	return w; 
}

vect homo(double lambda, vect u){
	vect w = {lambda*u.x, lambda*u.y, lambda*u.z};
	return w;
}

double prod(vect u, vect v){
	return u.x*v.x + u.y*v.y + u.z*v.z; 
}

double distq(vect u, vect  v){
	vect w = sous(u,v);
	return prod(w, w);
}

double dist32(vect u, vect v){ //la puissance 3/2 de la distance, qui apparaît dans la formule de gravitation 
							   // a voir si on peut optimiser le calcul de la racine carré
	double d = distq(u, v); 
	return d*sqrt(d);
}

void std_init() {

	FILE * fp;
	fp = fopen("data.txt", "w");
	fprintf(fp, "%d %d\n", NPART, NTIME/SAMPLING); 
	fclose(fp);

	// rectification initiale du momentum, pas super important
	for (int i = 0; i < NPART ; i++){
		total_mass_sq += mass[i]*mass[i] ; //on calcule ça pour rectifier en priorité la vitesse des gros objets, pour lesquels le momentum sera moindre)
	}

	for (int i = 0; i < NPART ; i++){
		total_momentum = add(total_momentum, homo(mass[i], vel[i])) ; 
	}
	
	total_momentum = (vect){0, 0, 0};
	for (int i = 0; i < NPART ; i++){
		vel[i] = sous(vel[i], homo(mass[i] / total_mass_sq, total_momentum));
	}

}

void initialisation() {
	
	mass[0] = 1.99e30 ;	//SOLEIL
	staticpoint[0] = 1; 
	

	double v = 0 ;  //200, 400 : instable 450 : stable après un tour  800 : équilibre délicieux 
	//TERRE
	mass[1] = 5.97e24 ;
	pos[1].x = 1.496e11; 
	pos[1].y = 0.;
	pos[1].z = 0.;
	vel[1].y = 2.98e4 ; 
	//vel[1].x = v;
	staticpoint[1] = 1;

	//La terre "jumelle"
	mass[2] = 7e22 ;
	pos[2].x = 1.496e11; 
	pos[2].y = 3.84e8;
	vel[2].y = 2.98e4 ; 
	vel[2].x = 1e3;
	//vel[2].z = 1000;
	staticpoint[2] = 1; 

	mass[3] = 7e22 ;
	pos[3].x = 1.496e11; 
	pos[3].y = 3.84e8 * 4.;
	vel[3].y = 2.98e4 ; 
	vel[3].x = 5e2;
	//vel[2].z = 1000;
	staticpoint[3] = 1; 

	mass[4] = 7e22 ;
	pos[4].x = 1.496e11; 
	pos[4].y = 3.84e8 * 16.;
	vel[4].y = 2.98e4 ; 
	vel[4].x = 2.5e2;
	//vel[2].z = 1000;
	staticpoint[4] = 1; 

	std_init();

}

void gravcalc() {
	for (int i = 0; i < NPART ; i++){
		gravfield[i].x = 0; gravfield[i].y = 0; gravfield[i].z = 0 ;
	}
	
	vect newg ; 
	for (int i = 0; i < NPART ; i++){
		for (int j = 0; j < NPART; j++){
			if (i != j) {
				newg = homo(G*mass[i]/dist32(pos[i], pos[j]), sous(pos[i], pos[j])) ;//champ crée par la particule i au niveau de la particule j 
				gravfield[j] = add(gravfield[j], newg);
			}
		}
	}

}
	
void dynamengine(){
	for (int i = 0; i < NPART; i++){
		if (staticpoint[i]) {
			// simple méthode d'ordre 1, implicite, fin en bas de dynamengine
			vel[i] = add(vel[i], homo(dt, gravfield[i]));
		}
	}	

	// calcul erreur des moments : 
	total_momentum = (vect){0, 0, 0};
	for (int i = 0; i < NPART ; i++){
		total_momentum = add(total_momentum, homo(mass[i], vel[i])) ; 
	}
	
	// erreur calcul energie	
	new_energy = 0.;
	cinetique = 0. ; 
	
	for (int i = 0 ; i < NPART ; i++){
		// cinetique
		cinetique += 0.5 * mass[i] * prod(vel[i], vel[i]);
		for (int j = i+1 ; j < NPART ; j++){
			new_energy += - G * mass[i] * mass[j] / sqrt(distq(pos[i], pos[j]));
		}
	}

	new_energy += cinetique ;

	// rectification moments : 
	// pour eviter erreur de flottant peut être répeter deux fois la normalisation ? j'en doute...
	for (int i = 0; i < NPART ; i++){
		vel[i] = sous(vel[i], homo(mass[i] / total_mass_sq, total_momentum));
	}
	
	// commenter les 4 lignes suivantes si besoin de perf optimale
	//total_momentum = (vect){0, 0, 0};
	//for (int i = 0; i < NPART ; i++){
	//	total_momentum = add(total_momentum, homo(mass[i], vel[i])) ; 
	//}

	// rectification energie :
	// on se dit que dans un système à deux corps, l'énergie est équirépartie entre cinétique et potentielle, donc on pourra normaliser par deux fois la cinétique 
	//faire ||vel||^2 *= 1 + NE - E / 2EC
	if (((new_energy > energy) && (new_energy - energy < 0.1*cinetique)) || 
		((energy > new_energy) && (energy - new_energy < 0.1*cinetique))) {
		for (int i = 0 ; i < NPART ; i++){
			vel[i] = homo(sqrt(2 + (energy - new_energy) / cinetique), vel[i]);	
		}			
	}
	
	//	Commenter les 12 lignes suivantes si besoin perf.
	//new_energy = 0.;
	//cinetique = 0. ; 

	//for (int i = 0 ; i < NPART ; i++){
	//	// cinetique
	//	cinetique += 0.5 * mass[i] * prod(vel[i], vel[i]);
	//	for (int j = i+1 ; j < NPART ; j++){
	//		new_energy += - G * mass[i] * mass[j] / sqrt(distq(pos[i], pos[j]));
	//	}
	//}

	//new_energy += cinetique ;
	
	for (int i = 0; i < NPART; i++){
		if (staticpoint[i]) {
			pos[i] = add(pos[i],  homo(dt, vel[i]));
		}
	}	
}

void savesimul(FILE * fp){
	for (int i = 0; i < NPART; i++){
		fprintf(fp, "%lf %lf %lf,", pos[i].x, pos[i].y, pos[i].z); 
	}
	fprintf(fp, "\n");

	for (int i = 0; i < NPART; i++){
		fprintf(fp, "%lf %lf %lf,", vel[i].x, vel[i].y, vel[i].z); 
	}
	fprintf(fp, "\n");

	for (int i = 0; i < NPART; i++){
		fprintf(fp, "%lf %lf %lf,", gravfield[i].x, gravfield[i].y, gravfield[i].z); 
	}

	fprintf(fp, "\n");
}

void test_param(FILE * fp){
	fprintf(fp, "%lf %lf %lf ; %lf %lf \n", total_momentum.x, total_momentum.y, total_momentum.z, new_energy, cinetique); 

}
void testbin(FILE * fp){
	for (int i = 0; i < NPART; i++){
		fwrite(pos + i, sizeof(pos[i]), 1, fp);
	}

	for (int i = 0; i < NPART; i++){
		fwrite(vel + i, sizeof(vel[i]), 1, fp);
	}

	for (int i = 0; i < NPART; i++){
		fwrite(gravfield + i, sizeof(gravfield[i]), 1, fp);
	}

}

int main(){
	FILE * fbin = fopen("data.bin", "wb");
	FILE * ftxt = fopen("data.txt", "a");
	FILE * param = fopen("paramdata.txt", "w");
	initialisation(); 
	for (int k = 0; k <= NTIME ; k++){
		gravcalc();
		//testbin(fbin);
		if (k % SAMPLING == 0) {
			savesimul(ftxt);
		}
		dynamengine();
		test_param(param);
	}
	fclose(fbin);
	fclose(ftxt);

	return(0);
}



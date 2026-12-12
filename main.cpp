//Shard of Ascension team generator

//the second "level" of Shard of Ascension is best beaten if players split their team into three smaller "teams". Each of these teams needs (in rough order of priority):
//an operator, who can navigate the chasm and communicate with the other operator and wheelman
//a hero, who can keep the operator alive
//a wheelman, who can navigate the chasm
//a gunner, who can work with the wheelman to destroy chasm defenses

//this tool is intended to:
//take in a list of players and their skill in each of the four roles (operator, hero, wheelman, gunner)
//generate the optimal 3-team roster

//honestly, I'm just kinda makin' this in case one of our usual players can't make it


//some notable flaws in this logic:
//below 6 players, it might be very wrong; I haven't tested it nor designed it for this case
//I have never attempted this level with more than nine players, so I have no idea how teams of 10+ should be divided. This code does not consider 10+-plater-specific complications like having to take a fourth 'Hog or have one guy sprint alongside it.
//make sure that none of your players' names start with the same letter, bc it'll break everything lmao

#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <string>
#include <iostream>
#include <algorithm> //for std::sort

typedef struct {
	std::string name;
	int playerNum;
	char shorthand;

	int operatorSkill;
	int heroSkill;
	int wheelmanSkill;
	int gunnerSkill;

	bool isDesignatedOp;
	bool isDesignatedGunner;
	bool isChaingunOp;
} Player;

bool compareOp(Player a, Player b) {
	return a.operatorSkill < b.operatorSkill; //strongest ops go at the END of the vector
}

bool compareHero(Player a, Player b) {
	return a.heroSkill > b.heroSkill; //strongest soldiers go at the START of the vector
}

bool comparechaingun(Player a, Player b) {
	return a.gunnerSkill > b.gunnerSkill; //best shooters go at the START of the vector
}

bool compareWheelman(Player a, Player b) {
	return a.wheelmanSkill > b.wheelmanSkill; //best wheelmen go at the START of the vector
}

int main() {
	//generate an empty pile of players:
	std::vector<Player> players;

	//step 1: who is playing?
	std::string playerName = "DEFAULT_NAME_LOOP"; //if you ever see this name, something is wrong
	for (int playerNum = 1; playerName != "done"; playerNum++) { //until the player types "done" as a player name:
		//list all previous players (so they don't enter nobody twice):
		for (int playerBeingListed = 0; playerBeingListed < playerNum - 1; playerBeingListed++) {
			//printf("debug: playerName: %s playerNum: %d playerBeingListed: %d\n", playerName.c_str(), playerNum, playerBeingListed);
			printf("Player %d: %s\n", playerBeingListed + 1, players[playerBeingListed].name.c_str());
		}

		printf("\nEnter \"done\" when finished\nEnter player %d name: ", playerNum);
		std::cin >> playerName;
		//printf("debug: playerName: %s", playerName.c_str());
		if (playerName != "done") {
			Player newPlayer;
			newPlayer.name = playerName;
			newPlayer.shorthand = playerName[0];
			newPlayer.isDesignatedOp = false; //we'll set the three best ops to 1 once we have errbody
			newPlayer.isDesignatedGunner = false;
			players.push_back(newPlayer);
		}
	}

	printf("\nThank you.\nFinal players list:\n");
	for (int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		printf("%c - %s\n", players[playerBeingListed].shorthand, players[playerBeingListed].name.c_str());
	}
	
	//step 2: how good are the players?
	std::string usrOrder = "DEFAULT_ORDER";
	for (char OrderIsWrong = 'j'; OrderIsWrong != 'y'; ) {
		printf("\nUsing their shorthand initial, order the players from best driver to worst:\n");
		std::cin >> usrOrder;
		printf("Is this correct? (y/n)\n");
		std::cin >> OrderIsWrong;
	}
	for (int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		for(int orderIndex = 0; orderIndex < players.size(); orderIndex++) {
			if (players[playerBeingListed].shorthand == usrOrder[orderIndex]) {
				players[playerBeingListed].wheelmanSkill = players.size() - orderIndex;
			}
		}
	}
	for (char OrderIsWrong = 'j'; OrderIsWrong != 'y'; ) {
		printf("\nUsing their shorthand initial, order the players from best Warthog gunner to worst:\n");
		std::cin >> usrOrder;
		printf("Is this correct? (y/n)\n");
		std::cin >> OrderIsWrong;
	}
	for (int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		for (int orderIndex = 0; orderIndex < players.size(); orderIndex++) {
			if (players[playerBeingListed].shorthand == usrOrder[orderIndex]) {
				players[playerBeingListed].gunnerSkill = players.size() - orderIndex;
			}
		}
	}
	for (char OrderIsWrong = 'j'; OrderIsWrong != 'y'; ) {
		printf("\nUsing their shorthand initial, order the players from best mazebuilder to worst:\n");
		std::cin >> usrOrder;
		printf("Is this correct? (y/n)\n");
		std::cin >> OrderIsWrong;
	}
	for (int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		for (int orderIndex = 0; orderIndex < players.size(); orderIndex++) {
			if (players[playerBeingListed].shorthand == usrOrder[orderIndex]) {
				players[playerBeingListed].operatorSkill = players.size() - orderIndex;
			}
		}
	}
	for (char OrderIsWrong = 'j'; OrderIsWrong != 'y'; ) {
		printf("\nUsing their shorthand initial, order the players from most lethal in a fight to least:\n");
		std::cin >> usrOrder;
		printf("Is this correct? (y/n)\n");
		std::cin >> OrderIsWrong;
	}
	for (int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		for (int orderIndex = 0; orderIndex < players.size(); orderIndex++) {
			if (players[playerBeingListed].shorthand == usrOrder[orderIndex]) {
				players[playerBeingListed].heroSkill = players.size() - orderIndex;
			}
		}
	}

	std::sort(players.begin(), players.end(), compareOp);

	//debugging code:
	for(int playerBeingListed = 0; playerBeingListed < players.size(); playerBeingListed++) {
		printf("debug: %s's wheelman skill is %d\n", players[playerBeingListed].name.c_str(), players[playerBeingListed].wheelmanSkill);
		printf("debug: %s's gunner skill is %d\n", players[playerBeingListed].name.c_str(), players[playerBeingListed].gunnerSkill);
		printf("debug: %s's operator skill is %d\n", players[playerBeingListed].name.c_str(), players[playerBeingListed].operatorSkill);
		printf("debug: %s's hero skill is %d\n", players[playerBeingListed].name.c_str(), players[playerBeingListed].heroSkill);
	}

	std::vector<Player> legacyPlayers = players; //just in case I need an unedited list later
	
	//operator is the most important role, so we'll start by designating the three best operators as the three team operators. This is not necessarily optimal, but it's a good starting point and I don't have time to do anything more complicated.
	Player op1 = players.back();
	op1.isDesignatedOp = true;
	printf("debug: designating %s as op1\n", op1.name.c_str());
	players.pop_back();
	Player op2 = players.back();
	op2.isDesignatedOp = true;
	printf("debug: designating %s as op2\n", op2.name.c_str());
	players.pop_back();
	Player op3 = players.back();
	op3.isDesignatedOp = true;
	printf("debug: designating %s as op3\n", op3.name.c_str());
	players.pop_back();

	//divide the other motherfuckers into three teams of roughly equal lethality to defend the above ops
	std::vector<Player> Eagle;
	std::vector<Player> Falcon;
	std::vector<Player> Hawk;
	std::sort(players.begin(), players.end(), compareHero);
	for(int i = 0; i < players.size(); i++) {
		if (i%6 == 0 || i%6 == 5) {
			Eagle.push_back(players[i]);
			printf("debug: designating %s as Eagle\n", players[i].name.c_str());
		} else if (i%6 == 1 || i%6 == 4) {
			Falcon.push_back(players[i]);
			printf("debug: designating %s as Falcon\n", players[i].name.c_str());
		} else if (i%6 == 2 || i%6 == 3) {
			Hawk.push_back(players[i]);
			printf("debug: designating %s as Hawk\n", players[i].name.c_str());
		}
		else {
			printf("debug: error in hero distribution modulo logic\n");
		}
	}
	std::sort(Eagle.begin(), Eagle.end(), comparechaingun);
	std::sort(Falcon.begin(), Falcon.end(), comparechaingun);
	std::sort(Hawk.begin(), Hawk.end(), comparechaingun);
	std::vector<Player> potentialchaingunners;
	potentialchaingunners.push_back(op1);
	potentialchaingunners.push_back(op2);
	potentialchaingunners.push_back(op3);
	potentialchaingunners.push_back(Eagle[0]);
	potentialchaingunners.push_back(Falcon[0]);
	potentialchaingunners.push_back(Hawk[0]);
	std::sort(potentialchaingunners.begin(), potentialchaingunners.end(), comparechaingun);
	int chaingunOps = 0;
	for(int i = 0; i < 3; i++) {
		potentialchaingunners[i].isDesignatedGunner = true;
		printf("debug: %s will shoot at robots from the 'Hog\n", potentialchaingunners[i].name.c_str());
		if(potentialchaingunners[i].isDesignatedOp) {
			potentialchaingunners[i].isChaingunOp = true;
			chaingunOps++;
			printf("debug: this is notable, as they are also a good bridgebuilder and therefore very useful for this scenario\n");
		}
	}

	std::vector<Player> ops;
	ops.push_back(op1);
	ops.push_back(op2);
	ops.push_back(op3);

	//code got pissed if I initialized shit in the switch so I'm doin' it out here:
	bool eagleHasOp = 0;
	bool falconHasOp = 0;
	bool hawkHasOp = 0;
	std::vector<Player> nonGunOps;
	Player EagleTotal;
	EagleTotal.gunnerSkill = 0;
	EagleTotal.operatorSkill = 0;
	EagleTotal.heroSkill = 0;
	EagleTotal.wheelmanSkill = 0;
	EagleTotal.name = "Eagle";
	Player FalconTotal;
	FalconTotal.gunnerSkill = 0;
	FalconTotal.operatorSkill = 0;
	FalconTotal.heroSkill = 0;
	FalconTotal.wheelmanSkill = 0;
	FalconTotal.name = "Falcon";
	Player HawkTotal;
	HawkTotal.gunnerSkill = 0;
	HawkTotal.operatorSkill = 0;
	HawkTotal.heroSkill = 0;
	HawkTotal.wheelmanSkill = 0;
	HawkTotal.name = "Hawk";
	for (int i = 0; i < Eagle.size(); i++) {
		EagleTotal.gunnerSkill += Eagle[i].gunnerSkill;
		EagleTotal.operatorSkill += Eagle[i].operatorSkill;
		EagleTotal.heroSkill += Eagle[i].heroSkill;
		EagleTotal.wheelmanSkill += Eagle[i].wheelmanSkill;
	}
	for (int i = 0; i < Falcon.size(); i++) {
		FalconTotal.gunnerSkill += Falcon[i].gunnerSkill;
		FalconTotal.operatorSkill += Falcon[i].operatorSkill;
		FalconTotal.heroSkill += Falcon[i].heroSkill;
		FalconTotal.wheelmanSkill += Falcon[i].wheelmanSkill;
	}
	for (int i = 0; i < Hawk.size(); i++) {
		HawkTotal.gunnerSkill += Hawk[i].gunnerSkill;
		HawkTotal.operatorSkill += Hawk[i].operatorSkill;
		HawkTotal.heroSkill += Hawk[i].heroSkill;
		HawkTotal.wheelmanSkill += Hawk[i].wheelmanSkill;
	}
	std::vector<Player> teamTotals;
	teamTotals.push_back(EagleTotal);
	teamTotals.push_back(FalconTotal);
	teamTotals.push_back(HawkTotal);

	Player EagleMaxes;
	Player FalconMaxes;
	Player HawkMaxes;
	EagleMaxes.gunnerSkill = 0;
	FalconMaxes.gunnerSkill = 0;
	HawkMaxes.gunnerSkill = 0;
	EagleMaxes.operatorSkill = 0;
	FalconMaxes.operatorSkill = 0;
	HawkMaxes.operatorSkill = 0;
	EagleMaxes.heroSkill = 0;
	FalconMaxes.heroSkill = 0;
	HawkMaxes.heroSkill = 0;
	EagleMaxes.wheelmanSkill = 0;
	FalconMaxes.wheelmanSkill = 0;
	HawkMaxes.wheelmanSkill = 0;
	EagleMaxes.name = "Eagle";
	FalconMaxes.name = "Falcon";
	HawkMaxes.name = "Hawk";
	for (int i = 0; i < Eagle.size(); i++) {
		if (Eagle[i].gunnerSkill > EagleMaxes.gunnerSkill) {
			EagleMaxes.gunnerSkill = Eagle[i].gunnerSkill;
		}
		if (Eagle[i].operatorSkill > EagleMaxes.operatorSkill) {
			EagleMaxes.operatorSkill = Eagle[i].operatorSkill;
		}
		if (Eagle[i].heroSkill > EagleMaxes.heroSkill) {
			EagleMaxes.heroSkill = Eagle[i].heroSkill;
		}
		if (Eagle[i].wheelmanSkill > EagleMaxes.wheelmanSkill) {
			EagleMaxes.wheelmanSkill = Eagle[i].wheelmanSkill;
		}
	}
	for (int i = 0; i < Falcon.size(); i++) {
		if (Falcon[i].gunnerSkill > FalconMaxes.gunnerSkill) {
			FalconMaxes.gunnerSkill = Falcon[i].gunnerSkill;
		}
		if (Falcon[i].operatorSkill > FalconMaxes.operatorSkill) {
			FalconMaxes.operatorSkill = Falcon[i].operatorSkill;
		}
		if (Falcon[i].heroSkill > FalconMaxes.heroSkill) {
			FalconMaxes.heroSkill = Falcon[i].heroSkill;
		}
		if (Falcon[i].wheelmanSkill > FalconMaxes.wheelmanSkill) {
			FalconMaxes.wheelmanSkill = Falcon[i].wheelmanSkill;
		}
	}
	for (int i = 0; i < Hawk.size(); i++) {
		if (Hawk[i].gunnerSkill > HawkMaxes.gunnerSkill) {
			HawkMaxes.gunnerSkill = Hawk[i].gunnerSkill;
		}
		if (Hawk[i].operatorSkill > HawkMaxes.operatorSkill) {
			HawkMaxes.operatorSkill = Hawk[i].operatorSkill;
		}
		if (Hawk[i].heroSkill > HawkMaxes.heroSkill) {
			HawkMaxes.heroSkill = Hawk[i].heroSkill;
		}
		if (Hawk[i].wheelmanSkill > HawkMaxes.wheelmanSkill) {
			HawkMaxes.wheelmanSkill = Hawk[i].wheelmanSkill;
		}
	}
	std::vector<Player> teamMaxes;
	teamMaxes.push_back(EagleMaxes);
	teamMaxes.push_back(FalconMaxes);
	teamMaxes.push_back(HawkMaxes);

	switch(chaingunOps) {
		case 0:
			printf("debug: no ops are good gunners, so we'll just have the best three gunners shoot\n");
			//TODO: this exceptionally rare but rather complicated case
			break;
		case 1:
			printf("debug: one of the ops is a good gunner, so we'll have them shoot and then assign the other two gunners to the other teams\n");
			//step 1: assign the gun-op to their team:
			std::sort(teamMaxes.begin(), teamMaxes.end(), comparechaingun);
			if (teamMaxes[2].name == "Eagle") {
				for(int i = 0; i < 3; i++) {
					if (potentialchaingunners[i].isDesignatedOp) {
						Eagle.push_back(potentialchaingunners[i]);
						printf("debug: assigning %s to Eagle bc he's busted at this encounter\n", potentialchaingunners[i].name.c_str());
						eagleHasOp = true;
					}
					else {
						nonGunOps.push_back(potentialchaingunners[i]);
					}
				}
			}
			else if (teamMaxes[2].name == "Falcon") {
				for(int i = 0; i < 3; i++) {
					if (potentialchaingunners[i].isDesignatedOp) {
						Falcon.push_back(potentialchaingunners[i]);
						printf("debug: assigning %s to Falcon bc he's busted at this encounter\n", potentialchaingunners[i].name.c_str());
						falconHasOp = true;
					}
					else {
						nonGunOps.push_back(potentialchaingunners[i]);
					}
				}
			}
			else if (teamMaxes[2].name == "Hawk") {
				for(int i = 0; i < 3; i++) {
					if (potentialchaingunners[i].isDesignatedOp) {
						Hawk.push_back(potentialchaingunners[i]);
						printf("debug: assigning %s to Hawk bc he's busted at this encounter\n", potentialchaingunners[i].name.c_str());
						hawkHasOp = true;
					}
					else {
						nonGunOps.push_back(potentialchaingunners[i]);
					}
				}
			}
			else {
				printf("debug: error in assigning the GOAT, case 1\n");
			}
			//step 2: assign the better wheelman to the better op
			std::sort(teamMaxes.begin(), teamMaxes.end(), compareWheelman);
			std::sort(nonGunOps.begin(), nonGunOps.end(), comparechaingun);
			for (int i = 0; i < 3; i++) {
				if (teamMaxes[i].name == "Eagle") {
					if (!eagleHasOp) {
						Eagle.push_back(nonGunOps.back());
						printf("debug: assigning %s to Eagle\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						eagleHasOp = true;
					}
				}
				else if (teamMaxes[i].name == "Falcon") {
					if (!falconHasOp) {
						Falcon.push_back(nonGunOps.back());
						printf("debug: assigning %s to Falcon\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						falconHasOp = true;
					}
				}
				else if (teamMaxes[i].name == "Hawk") {
					if (!hawkHasOp) {
						Hawk.push_back(nonGunOps.back());
						printf("debug: assigning %s to Hawk\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						hawkHasOp = true;
					}
				}
				else {
					printf("debug: error in wheels-to-ops, case 1\n");
				}
			}
			break;
		case 2:
			printf("debug: two of the ops are good gunners\n");
			//step 1: assign the non-gun op to the team with the best gunner:
			std::sort(teamMaxes.begin(), teamMaxes.end(), comparechaingun);
			for (int i = 0; i < 3; i++) {
				printf("debug: determining whether %s needs a gunner\n", potentialchaingunners[i].name.c_str());
				if (!potentialchaingunners[i].isDesignatedOp) {
					if (teamMaxes[0].name == "Eagle") {
						Eagle.push_back(ops[i]); //note that the first three members of potentialchaingunners are op1, op2, and op3 in that order
						printf("debug: assigning %s to Eagle bc they're better chaingunners than he is\n", ops[0].name.c_str());
						eagleHasOp = true;
					}
					else if (teamMaxes[0].name == "Falcon") {
						Falcon.push_back(ops[i]);
						printf("debug: assigning %s to Falcon bc they're better chaingunners than he is\n", ops[0].name.c_str());
						falconHasOp = true;
					}
					else if (teamMaxes[0].name == "Hawk") {
						Hawk.push_back(ops[i]);
						printf("debug: assigning %s to Hawk bc they're better chaingunners than he is\n", ops[0].name.c_str());
						hawkHasOp = true;
					}
					else {
						printf("debug: error in turret-to-op, case 2\n");
					}
				}
				else {
					nonGunOps.push_back(potentialchaingunners[i]); //note how this puts the best op at the START of the vector, which is what we want this time
				}
			}
			//step 2: assign the better wheelman to the better op
			std::sort(teamMaxes.begin(), teamMaxes.end(), compareWheelman);
			for(int i = 0; i < 3; i++) {
				if (teamMaxes[i].name == "Eagle") {
					if(!eagleHasOp) {
						Eagle.push_back(nonGunOps.back());
						printf("debug: assigning %s to Eagle\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						eagleHasOp = true;
					}
				} else if (teamMaxes[i].name == "Falcon") {
					if(!falconHasOp) {
						Falcon.push_back(nonGunOps.back());
						printf("debug: assigning %s to Falcon\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						falconHasOp = true;
					}
				} else if (teamMaxes[i].name == "Hawk") {
					if(!hawkHasOp) {
						Hawk.push_back(nonGunOps.back());
						printf("debug: assigning %s to Hawk\n", nonGunOps.back().name.c_str());
						nonGunOps.pop_back();
						hawkHasOp = true;
					}
				}
				else {
					printf("debug: error in wheels-to-turretops, case 2\n");
				}
			}

			

			break;
		case 3:
			printf("debug: all three ops are good gunners, so your wheelmen had better be good with rifles\n");
			//pair the worst driver with the worst op: the other team's ops will be helping him
			//similarly, pair the best driver with the best op: the Hogfather don't need no help
			
			//vector "ops" is already sorted--the best op is at the start and the worst is at the end
			std::sort(teamMaxes.begin(), teamMaxes.end(), compareWheelman);
			for(int i = 0; i<3; i++) {
				if (teamMaxes[i].name == "Eagle") {
					Eagle.push_back(ops[i]);
					printf("debug: assigning %s to Eagle\n", ops[i].name.c_str());
					eagleHasOp = true;
				} else if (teamMaxes[i].name == "Falcon") {
					Falcon.push_back(ops[i]);
					printf("debug: assigning %s to Falcon\n", ops[i].name.c_str());
					falconHasOp = true;
				} else if (teamMaxes[i].name == "Hawk") {
					Hawk.push_back(ops[i]);
					printf("debug: assigning %s to Hawk\n", ops[i].name.c_str());
					hawkHasOp = true;
				}
				else {
					printf("debug: error in wheels-to-ops, case 3\n");
				}
			}
			break;
		default:
			printf("debug: error in chaingunOps switch logic\n");
	}

	printf("\nEagle:\n");
	for(int i = 0; i < Eagle.size(); i++) {
		printf("%s\n", Eagle[i].name.c_str());
	}
	printf("\nFalcon:\n");
	for(int i = 0; i < Falcon.size(); i++) {
		printf("%s\n", Falcon[i].name.c_str());
	}
	printf("\nHawk:\n");
	for(int i = 0; i < Hawk.size(); i++) {
		printf("%s\n", Hawk[i].name.c_str());
	}
	

	//step 5: in which order should the teams go?

	return 0;
}
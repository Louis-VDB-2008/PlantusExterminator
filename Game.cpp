#include "Game.hpp"






void recommencer(Game& game)
{
}

void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu, bool* PlayerShoot)
{
	// Lire le fichier txt pour obtenir les informations sur le niveau
	// afficher le niveau en fonction des informations lues
	// afficher les ennemis en fonction des informations lues
	// afficher le joueur en fonction des informations lues
	game.player.Move(secondes, dx, dy, game.playerData);
	// Ennemies::move(secondes) // fonction de mouvement des ennemis dans la classe Ennemies qui recupere les nouvelles coordonnes des ennemis
	
	
	if (*PlayerShoot == true) {
		Bullet bullet(game.player.shoot(game.playerData));
		game.bulletsData.push_back(bullet);
		PlayerShoot = false;
	}

	for (int i = 0; i < game.bulletsData.size(); i++) {
		game.bulletsData[i].Move(secondes, dx, dy, game.bulletsData[i]);
	}
	// vérifier les collisions entre le joueur et les ennemis et leurs projectiles

}

bool victoire(const Game& game)
{
	return false;
}


// dans run fonction qui fait bullet.move pour chaque bullet
// hugo doit faire un tableau de bullet
// appeler ennemis.shoot avec un timer
// fonction qui verifie update pour pouvoir lancer le game over
// ficheir txt, Ennemi::spawnEnemy(x,y, type), time 
// assets pour player ennemi; zombies avec hélice, liane pour tenir la plante 
// for (i in range taille ennemi) verifie update de ennemy[i] et le detruit 
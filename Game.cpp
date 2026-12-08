#include "Game.hpp"






void recommencer(Game& game)
{
}

void run(Game& game, float dx, float dy, float secondes, SDL_Renderer& rendu)
{

	// Lire le fichier txt pour obtenir les informations sur le niveau
	// afficher le niveau en fonction des informations lues
	// afficher les ennemis en fonction des informations lues
	// afficher le joueur en fonction des informations lues
	game.player.Move(secondes, dx, dy, game.playerData);
	// Ennemies::move(secondes) // fonction de mouvement des ennemis dans la classe Ennemies qui recupere les nouvelles coordonnes des ennemis
	// Player::shoot() // fonction de tir du joueur dans la classe Player qui recupere les nouvelles coordonnes des projectiles du joueur
	// vérifier les collisions entre le joueur et les ennemis et leurs projectiles

}

bool victoire(const Game& game)
{
	return false;
}

#include "Scene.h"
#include <vector>

class Player;
class Ball;
class RugbyScene : public Scene {

	std::vector<Player*>m_equipes[2];
	Ball* m_ball;
	bool m_isPaused = false;
	bool m_isDebug = false;
	bool m_isBallPaused = false;
	bool m_isShowText = false;
	Player* pEntitySelected;

private:
	int score1 = 0;
	int score2 = 0;
	void TrySetSelectedEntity(Player* pEntity, int x, int y);

public:
	void CheckTry();
	int GetBallTeam();
	Ball* GetBall() { return m_ball; }
	bool IsPaused() const { return m_isPaused; }
	bool IsBallPaused() const { return m_isBallPaused; }
	bool IsShowText() const { return m_isShowText; }

	bool IsDebug() const { return m_isDebug; }

	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;
	bool isBehindBallPlayer(Player* player);
	Player* GetSafePassTarget(float demarcatedY, int disthasball);
	Player* GetClosestMate();
	void GoToDemarcated(float* demarcatedY, float* ennemycloseX, float* ennemyfarX);
	void PassMateDemarcated(float demarcatedY);
	std::vector<Player*> GetPlayersInTeam(int team);
	
};

float GetDistance(float x1, float y1, float x2, float y2);
float GetDistance(sf::Vector2f pos1, sf::Vector2f pos2);
int NombreAleatoire(int min, int max);

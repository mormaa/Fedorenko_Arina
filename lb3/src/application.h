#ifndef GAME_APPLICATION_H_
#define GAME_APPLICATION_H_

#include "key_bindings.h"
#include "notice.h"
#include "renderer.h"

//читает настройки, выбирает визуализацию
class Application {
public:
	Application();

	void Run();

private:
	void RunWithRenderer(const IRenderer& renderer) ;

	KeyBindings key_bindings_;
	bool controls_loaded_;
	Notice controls_problem_;
};

#endif
#include "application.h"

#include <cstdlib>
#include <ctime>

#include "console_input.h"
#include "console_renderer.h"
#include "file_style.h"
#include "game_builder.h"
#include "game_loader.h"
#include "game_session.h"
#include "main_menu.h"
#include "standard_style.h"

Application::Application() : controls_loaded_(false), controls_problem_(Notice::kControlsFileMissing){}

//если файл render.txt правильный, то поле рисуется по нему, иначе стандартными символами
void Application::Run() {
	srand(time(0));
	controls_loaded_ = key_bindings_.LoadFromFile("controls.txt", controls_problem_);

	FileStyle file_style;
	Notice style_problem;
	if (file_style.LoadFromFile("render.txt", style_problem)){
		ConsoleRenderer<FileStyle> renderer(file_style);
		RunWithRenderer(renderer);
	} else {
		StandardStyle standard_style;
		ConsoleRenderer<StandardStyle> renderer(standard_style);
		renderer.ShowNotice(style_problem);
		RunWithRenderer(renderer);
	}
}

void Application::RunWithRenderer(const IRenderer& renderer) {
	if (!controls_loaded_)
		renderer.ShowNotice(controls_problem_);
	ConsoleInput input(key_bindings_);
	GameBuilder builder("levels.txt");
	GameLoader loader(builder);
	GameSession session(renderer, input, key_bindings_, loader, "save.txt");
	MainMenu menu(renderer, input, session, builder);
	menu.Run();
}
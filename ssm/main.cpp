#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include "SpiralSynthModular.h"
#include "SpiralSound/SpiralInfo.h"
#include "GraphSort.h"

SynthModular *synth;

void audioloop() {
	while(1) {
		if (!synth->CallbackMode()) {
			// do funky stuff
			synth->Update();
			if (!synth->IsBlockingOutputPluginReady() ||synth->IsPaused()) {
				usleep(10000);
			}
		} else {
			// the engine is currently in callback mode, so we don't
			// need to do anything unless we are switched back
			usleep(1000000);
		}
	}
}

int main(int argc, char **argv) {
    srand(time(NULL));
	SpiralInfo::Get()->LoadPrefs();
	synth = new SynthModular;
    //synth->LoadPlugins(cmd_pluginPath);
    audioloop();

    delete synth;
	return 1;
}

/*  SpiralSound
 *  Copyleft (C) 2000 David Griffiths <dave@pawfal.org>
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
*/

#include <iostream>
#include <fstream>
#include <stdlib.h>
#include "SpiralInfo.h"
#include "../SpiralSynthPluginLocation.h"

float RandFloat (float s, float e) {
      return s+((rand()%10000/10000.0)*(e-s));
}




string SpiralInfo::LOCALE      = "EN";
int    SpiralInfo::BUFSIZE     = 512;
int    SpiralInfo::FRAGSIZE    = 256;
int    SpiralInfo::FRAGCOUNT   = 8;
int    SpiralInfo::SAMPLERATE  = 44100;
long   SpiralInfo::MAXSAMPLE   = 32767;
float  SpiralInfo::VALUECONV   = 1.0f/MAXSAMPLE;
int    SpiralInfo::FILTERGRAN  = 50;
string SpiralInfo::OUTPUTFILE  = "/dev/dsp";
string SpiralInfo::MIDIFILE    = "/dev/midi";
int    SpiralInfo::POLY        = 1;
bool   SpiralInfo::USEPLUGINLIST = false;

vector<string> SpiralInfo::PLUGINVEC;

string SpiralInfo::PLUGIN_PATH;

SpiralInfo* SpiralInfo::m_SpiralInfo=NULL;

SpiralInfo* SpiralInfo::Get() {
   if (!m_SpiralInfo) {
      m_SpiralInfo = new SpiralInfo;
   }
   return m_SpiralInfo;
}

SpiralInfo::SpiralInfo():
m_Version(1)
{
   m_ResFileName = getenv("HOME");
   m_ResFileName += "/.spiralmodular";
   PLUGIN_PATH = PLUGIN_PATH_LOCATION;
}

void SpiralInfo::LoadPrefs() {
     ifstream i (m_ResFileName.c_str());
     if (!i) {
        std::cerr << "Creating " << m_ResFileName << std::endl;
        SavePrefs ();
        return;
     }
     StreamInPrefs (i);
}

void SpiralInfo::SavePrefs() {
     ofstream o (m_ResFileName.c_str());
     StreamOutPrefs (o);
}

void SpiralInfo::StreamInPrefs (istream &s) {
     // These lines are from SpiralInfo
     char temp[256];
     s >> temp >> temp >> temp;
     s >> temp >> temp >> m_Version;
     s >> temp >> temp >> LOCALE;
     s >> temp >> temp >> BUFSIZE;
     s >> temp >> temp >> FRAGSIZE;
     s >> temp >> temp >> FRAGCOUNT;
     s >> temp >> temp >> SAMPLERATE;
     s >> temp >> temp >> FILTERGRAN;
     s >> temp >> temp >> OUTPUTFILE;
     s >> temp >> temp >> MIDIFILE;
     s >> temp >> temp >> USEPLUGINLIST;
     s >> temp >> temp >> POLY;
     if (m_Version>0) {
        s >> temp >> temp >> GUI_COLOUR;
        s >> temp >> temp >> SCOPE_BG_COLOUR;
        s >> temp >> temp >> SCOPE_FG_COLOUR;
        s >> temp >> temp >> SCOPE_SEL_COLOUR;
        s >> temp >> temp >> SCOPE_IND_COLOUR;
        s >> temp >> temp >> SCOPE_MRK_COLOUR;
     }
     s >> temp >> temp;
     s >> temp >> temp >> GUICOL_Tool;
     s >> temp >> temp >> GUICOL_Button;
     s >> temp >> temp >> GUICOL_Canvas;
     s >> temp >> temp >> GUICOL_Device;
     s >> temp >> temp >> GUIDEVICE_Box;
     s >> temp >> temp >> PLUGIN_PATH;
     s >> temp >> temp;
     string st;
     PLUGINVEC.clear();
     if (USEPLUGINLIST) {
        while (st!="end" && !s.eof()) {
              s >> st;
              if (st!="end") PLUGINVEC.push_back (st);
        }
     }

#if __APPLE__
     // ignore custom paths, plugins are encapsulated in the app anyway
     // this prevents the program to fail if the user move the application icon
     PLUGIN_PATH = PLUGIN_PATH_LOCATION;
#endif
}

void SpiralInfo::StreamOutPrefs (ostream &s) {
     // These lines are from SpiralInfo
     s << "SpiralSound resource file" << std::endl << std::endl;
     s << "Version           = " << m_Version << std::endl;
     s << "Locale            = " << LOCALE << std::endl;
     s << "BufferSize        = " << BUFSIZE << std::endl;
     s << "FragmentSize      = " << FRAGSIZE << std::endl;
     s << "FragmentCount     = " << FRAGCOUNT << std::endl;
     s << "Samplerate        = " << SAMPLERATE << std::endl;
     s << "FilterGranularity = " << FILTERGRAN << std::endl;
     s << "Output            = " << OUTPUTFILE << std::endl;
     s << "UsePluginList     = " << USEPLUGINLIST << std::endl;
     s << "Polyphony         = " << POLY << std::endl;
     s << std::endl << "SpiralSynthModular Info:" << std::endl << std::endl;
     s << "PluginPath        = " << PLUGIN_PATH << std::endl << std::endl;
     s << "PluginList        = " << std::endl;
     for (vector<string>::iterator i=PLUGINVEC.begin(); i!=PLUGINVEC.end(); i++) {
         s << *i << std::endl;
     }
     s << "end" << std::endl;
}

void SpiralInfo::Alert (string Text) {
     std::cerr << "Spiral alert: " << Text << std::endl;
}

void SpiralInfo::Log (string Text) {

}

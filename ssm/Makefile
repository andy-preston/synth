CC	=	gcc
CXX	=	g++
CFLAGS	=
CXXFLAGS=
INCPATH	=
LINK	=	g++
LFLAGS	=
LIBS	=  -lm -ldl -lpthread
MOC     = moc
UIC	=

HEADERS =	SpiralSynthModular.h \
		GraphSort.h \
		SpiralSynthPluginLocation.h \
		SpiralSound/SpiralInfo.h \
		SpiralSound/Sample.h \
		SpiralSound/PluginManager.h \
		SpiralSound/ChannelHandler.h \
		SpiralSound/Plugins/SpiralPlugin.h
SOURCES =	main.cpp \
		SpiralSynthModular.C \
		GraphSort.C \
		SpiralSound/SpiralInfo.C \
		SpiralSound/Sample.C \
		SpiralSound/PluginManager.C \
		SpiralSound/ChannelHandler.C \
		SpiralSound/Plugins/SpiralPlugin.C
OBJECTS =	main.o \
		SpiralSynthModular.o \
		GraphSort.o \
		SpiralSound/SpiralInfo.o \
		SpiralSound/Sample.o \
		SpiralSound/PluginManager.o \
		SpiralSound/ChannelHandler.o \
		SpiralSound/Plugins/SpiralPlugin.o
INTERFACES =
UICDECLS =
UICIMPLS =
SRCMOC	=
OBJMOC	=
DIST	=
TARGET	=	spiralsynthmodular

SUBDIRS	=	@PLUGINLIST@

####### Implicit rules

.SUFFIXES: .cpp .cxx .cc .C .c

.cpp.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cxx.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cc.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.C.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.c.o:
	$(CC) -c $(CFLAGS) $(INCPATH) -o $@ $<

####### Build rules

all: $(TARGET)
	list='$(SUBDIRS)'; \
	for subdir in $$list; do \
		(cd SpiralSound/Plugins/$$subdir ; make) \
		done;

$(TARGET): $(UICDECLS) $(OBJECTS) $(OBJMOC)
	$(LINK) $(LFLAGS) -o $(TARGET) $(OBJECTS) $(OBJMOC) $(LIBS)

moc: $(SRCMOC)

clean:
	-rm -f $(OBJECTS) $(OBJMOC) $(SRCMOC) $(UICIMPLS) $(UICDECLS) $(TARGET)
	-rm -f *~ core
	list='$(SUBDIRS)'; \
	for subdir in $$list; do \
		(cd SpiralSound/Plugins/$$subdir ; make clean) \
		done;

####### Compile

main.o : 	main.cpp \
		SpiralSynthModular.h

SpiralSynthModular.o: SpiralSynthModular.C \
		SpiralSynthModular.h \
		SpiralSound/SpiralInfo.h \
		SpiralSound/PluginManager.h \
		SpiralSound/Plugins/SpiralPlugin.h

GraphSort.o: GraphSort.C \
		GraphSort.h

SpiralSound/ChannelHandler.o: SpiralSound/ChannelHandler.C \
		SpiralSound/ChannelHandler.h

SpiralSound/SpiralInfo.o: SpiralSound/SpiralInfo.C \
		SpiralSynthPluginLocation.h \
		SpiralSound/SpiralInfo.h \
		SpiralSound/Sample.h

SpiralSound/Sample.o: SpiralSound/Sample.C \
		SpiralSound/Sample.h \
		SpiralSound/SpiralInfo.h

SpiralSound/Plugins/SpiralPlugin.o: SpiralSound/Plugins/SpiralPlugin.C \
		SpiralSound/Plugins/SpiralPlugin.h \
		SpiralSound/Sample.h \
		SpiralSound/SpiralInfo.h \
		SpiralSound/Sample.h

SpiralSound/PluginManager.o: SpiralSound/PluginManager.C \
		SpiralSound/PluginManager.h \
		SpiralSound/Sample.h \
		SpiralSound/SpiralInfo.h \
		SpiralSound/Sample.h \
		SpiralSound/Plugins/SpiralPlugin.h

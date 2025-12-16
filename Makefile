CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
PKG_CONFIG = pkg-config

# まずayatana-appindicatorを試し、なければappindicator3を使う
HAS_AYATANA = $(shell $(PKG_CONFIG) --exists ayatana-appindicator3-0.1 && echo "yes" || echo "no")

ifeq ($(HAS_AYATANA),yes)
GTK_CFLAGS = $(shell $(PKG_CONFIG) --cflags gtk+-3.0 ayatana-appindicator3-0.1) -DHAVE_AYATANA
GTK_LIBS = $(shell $(PKG_CONFIG) --libs gtk+-3.0 ayatana-appindicator3-0.1)
else
GTK_CFLAGS = $(shell $(PKG_CONFIG) --cflags gtk+-3.0 appindicator3-0.1)
GTK_LIBS = $(shell $(PKG_CONFIG) --libs gtk+-3.0 appindicator3-0.1)
endif

TARGET = launcher
SOURCE = launcher.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(GTK_CFLAGS) -o $(TARGET) $(SOURCE) $(GTK_LIBS)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	@echo "ビルドが完了しました。./launcher を実行してください。"

.PHONY: all clean install


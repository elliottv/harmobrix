DETECTED_OS := $(shell uname -s)

ifeq ($(DETECTED_OS),Linux)
    LIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -I/home/linuxbrew/.linuxbrew/include/ -L/home/linuxbrew/.linuxbrew/lib/
	SED := sed -i
endif

ifeq ($(DETECTED_OS),Darwin)
    LIBS := -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -I/opt/homebrew/include -L/opt/homebrew/lib
	SED := sed -i ''
endif

embed:
	mkdir -p src/content
	xxd -i ./files/gamecontrollerdb.txt | sed 's/unsigned char __files_gamecontrollerdb_txt/static const unsigned char gamecontrollerdb/' | grep -v "unsigned int"  > ./src/content/gamecontrollerdb.txt.h
	xxd -i ./files/levels.dat | sed 's/unsigned char __files_levels_dat/static const unsigned char levels/' | grep -v "unsigned int" > ./src/content/levels.dat.h

build: embed
	echo 'static const unsigned char background_shader[] = {' > ./src/content/background.fs.h
	(cat ./files/background.330.fs; printf '\0') | xxd -i >> ./src/content/background.fs.h
	echo '};' >> ./src/content/background.fs.h
	mkdir -p bin
	gcc $(shell find ./src -name '*.c' ! -name 'editor.c') -O2 $(LIBS) -o bin/harmobrix

run: build
	bin/harmobrix

editor:
	mkdir -p bin
	gcc src/editor.c $(LIBS) -o bin/editor
	bin/editor $(ARGS)

icon:
	gcc generate_icon.c $(LIBS) -o ./generate_icon
	./generate_icon
	rm -r generate_icon

clean:
	rm -rf bin
	rm -rf raymob

apk: APK_TASK := assembleDebug
apk: APK_VARIANT := debug

apk-release: APK_TASK := assembleRelease
apk-release: APK_VARIANT := release

apk apk-release: embed
	mkdir -p bin
	echo 'static const unsigned char background_shader[] = {' > ./src/content/background.fs.h
	(cat ./files/background.100.fs; printf '\0') | xxd -i >> ./src/content/background.fs.h
	echo '};' >> ./src/content/background.fs.h
	if [ ! -d "raymob" ] ; then git clone https://github.com/Bigfoot71/raymob.git; fi
	cp icons/icon.png ./raymob/app/src/main/ic_launcher-playstore.png
	cp gradle.properties ./raymob/gradle.properties
	cp -R ./icons/android/* ./raymob/app/src/main/res/
	cp -R ./src/* ./raymob/app/src/main/cpp/
	rm -r ./raymob/app/src/main/cpp/editor.c
	find ./raymob/app/src/main/cpp/ \( -name '*.c' -o -name '*.h' \) -not -path "./raymob/app/src/main/cpp/deps/*" -print0 | xargs -0 $(SED) 's/raylib\.h/raymob.h/g'
	chmod +x ./raymob/gradlew
	cd raymob; git submodule update --init --recursive
	cd ./raymob/app/src/main/cpp/deps/raylib; git checkout 6.2
	@if [ "$(APK_VARIANT)" = "release" ]; then \
		for cls in NativeLoader DisplayManager SoftKeyboard; do \
			grep -q -- "$$cls { \*; }" ./raymob/app/proguard-rules.pro || \
			echo "-keep class com.raylib.raymob.$$cls { *; }" >> ./raymob/app/proguard-rules.pro; \
		done; \
	fi
	cd raymob; ./gradlew $(APK_TASK)
	cp ./raymob/app/build/outputs/apk/$(APK_VARIANT)/*.apk ./bin/

windows: embed
	echo 'static const unsigned char background_shader[] = {' > ./src/content/background.fs.h
	(cat ./files/background.330.fs; printf '\0') | xxd -i >> ./src/content/background.fs.h
	echo '};' >> ./src/content/background.fs.h
	if [ ! -d "raylib" ] ; then git clone --depth 1 --branch 6.2 https://github.com/raysan5/raylib.git; fi
	cmake -S raylib -B raylib/build-windows \
		-DCMAKE_SYSTEM_NAME=Windows \
		-DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
		-DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
		-DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
		-DBUILD_EXAMPLES=OFF \
		-DBUILD_SHARED_LIBS=OFF \
		-DCMAKE_BUILD_TYPE=Release
	cmake --build raylib/build-windows --parallel
	mkdir -p raylib-windows/include raylib-windows/lib
	cp raylib/src/raylib.h raylib-windows/include/
	cp raylib/src/rlgl.h raylib-windows/include/
	cp raylib/build-windows/raylib/libraylib.a raylib-windows/lib/
	mkdir -p bin
	x86_64-w64-mingw32-windres -I. -i windows.rc -o bin/windows.res.o
	x86_64-w64-mingw32-gcc $(shell find ./src -name '*.c' ! -name 'editor.c') \
		bin/windows.res.o \
		-O2 \
		-I./raylib-windows/include \
		-L./raylib-windows/lib \
		-o bin/harmobrix.exe \
		-lraylib -lopengl32 -lgdi32 -lwinmm -lm -static -mwindows
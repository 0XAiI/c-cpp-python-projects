#include <cs50.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH 1024
#define MAX_COMMAND 4096

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path) mkdir(path, 0777)
#endif

bool is_valid_link(const char *link) {
  if (link == NULL) {
    return false;
  }
  return (strstr(link, "youtube.com/watch?v=") != NULL) ||
         (strstr(link, "youtu.be/") != NULL);
}

bool escape_shell_arg(char *dst, size_t dst_len, const char *src) {
  if (dst == NULL || src == NULL || dst_len == 0) {
    return false;
  }

  size_t j = 0;
  for (size_t i = 0; src[i] != '\0'; i++) {
    char c = src[i];
    if (c == '"' || c == '\\' || c == '$' || c == '`') {
      if (j + 2 >= dst_len) {
        return false;
      }
      dst[j++] = '\\';
      dst[j++] = c;
    } else {
      if (j + 1 >= dst_len) {
        return false;
      }
      dst[j++] = c;
    }
  }

  dst[j] = '\0';
  return true;
}

void play_file(const char *path) {
  if (path == NULL) {
    fprintf(stderr, "Error: NULL path provided\n");
    return;
  }

  printf("Playing: %s\n", path);
  char command[MAX_COMMAND];
  snprintf(command, sizeof(command), "mpv \"%s\"", path);

  if (system(command) != 0) {
    fprintf(stderr, "Failed to play file: %s\n", path);
  }
}

bool download_media(const char *link, const char *format, const char *options) {
  if (link == NULL || format == NULL || options == NULL) {
    fprintf(stderr, "Error: Invalid parameters\n");
    return false;
  }

  MKDIR("Music");

  // Final file path (used for the "play it now" step)
  char output[MAX_PATH];
  snprintf(output, sizeof(output), "./Music/default_output.%s", format);

  char escaped_link[MAX_PATH];
  if (!escape_shell_arg(escaped_link, sizeof(escaped_link), link)) {
    fprintf(stderr, "Error: link could not be processed safely\n");
    return false;
  }

  char command[MAX_COMMAND];
  snprintf(command, sizeof(command),
           "yt-dlp --no-playlist --force-overwrites %s "
           "-o \"./Music/default_output.%%(ext)s\" \"%s\"",
           options, escaped_link);

  printf("Downloading %s...\n", format);
  int result = system(command);

  if (result != 0) {
    fprintf(stderr, "Download failed.\n");
    return false;
  }

  printf("Downloaded to %s\n", output);

  string choice = get_string("Play it now? (y/n): ");
  if (choice != NULL && (choice[0] == 'y' || choice[0] == 'Y')) {
    play_file(output);
  }

  return true;
}

void download_media_menu(const char *prompt, const char *format,
                         const char *options) {
  if (!prompt)
    return;

  string link = get_string("%s", prompt);

  if (link == NULL) {
    return;
  }

  if (!is_valid_link(link)) {
    fprintf(stderr, "Invalid YouTube link.\n");
    return;
  }

  download_media(link, format, options);
}

void download_mp4(void) {
  download_media_menu("Enter MP4 YouTube link: ", "mp4",
                      "-f \"bv*[ext=mp4]+ba[ext=m4a]/b[ext=mp4]/bv*+ba/b\" "
                      "--merge-output-format mp4");
}

void download_mp3(void) {
  download_media_menu("Enter MP3 YouTube link: ", "mp3",
                      "-x --audio-format mp3");
}

void download_wav(void) {
  download_media_menu("Enter WAV YouTube link: ", "wav",
                      "-x --audio-format wav");
}

#ifdef __linux__
bool install_dependencies_for_linux(void) {
  if (system("which yt-dlp > /dev/null") != 0 ||
      system("which mpv > /dev/null") != 0 ||
      system("which ffmpeg > /dev/null") != 0) {
    string resp = get_string(
        "\nRequired tools not found. Install yt-dlp, mpv and ffmpeg? (y/n): ");

    if (resp == NULL) {
      return false;
    }

    if (resp[0] == 'y' || resp[0] == 'Y') {
      if (system("sudo apt install -y yt-dlp mpv ffmpeg") != 0) {
        fprintf(stderr, "Installation failed. Please install manually.\n");
        return false;
      }
      printf("Dependencies installed successfully.\n");
    }
  }
  return true;
}
#endif

#ifdef _WIN32
bool install_dependencies_for_windows(void) {
  if (system("where yt-dlp > nul 2>&1") != 0 ||
      system("where mpv > nul 2>&1") != 0 ||
      system("where ffmpeg > nul 2>&1") != 0) {
    string resp = get_string(
        "Required tools not found. Install yt-dlp, mpv and ffmpeg? (y/n): ");

    if (resp == NULL) {
      return false;
    }

    if (resp[0] == 'y' || resp[0] == 'Y') {
      if (system("winget install yt-dlp.yt-dlp > nul") != 0 ||
          system("winget install -e --id mpv.net > nul") != 0 ||
          system("winget install -e --id Gyan.FFmpeg > nul") != 0) {
        fprintf(stderr, "Installation failed. Please install manually.\n");
        return false;
      }
      printf("Dependencies installed successfully. Restart your terminal so "
             "the new tools are found.\n");
    }
  }
  return true;
}
#endif

void menu(void) {
#ifdef __linux__
  if (!install_dependencies_for_linux()) {
    return;
  }
#endif

#ifdef _WIN32
  if (!install_dependencies_for_windows()) {
    return;
  }
#endif

  while (true) {
    printf("\n==== YouTube Media Downloader ====\n");
    printf("1. Download MP4 Video\n");
    printf("2. Download MP3 Audio\n");
    printf("3. Download WAV Audio\n");
    printf("4. Exit\n");

    string choice = get_string("Choose an option: ");

    if (choice == NULL) {
      return; // EOF (Ctrl+D) - exit instead of looping forever
    }

    if (choice[0] == '1') {
      download_mp4();
    } else if (choice[0] == '2') {
      download_mp3();
    } else if (choice[0] == '3') {
      download_wav();
    } else if (choice[0] == '4') {
      printf("Goodbye!\n");
      return;
    } else {
      printf("Invalid choice. Try again.\n");
    }
  }
}

int main(void) {
  menu();
  return 0;
}

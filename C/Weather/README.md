# Weather

Fetches the current weather for Algerian cities from the OpenWeatherMap API.

## Features

- Accepts city names from the list of 58 Algerian provinces.
- Shows temperature, humidity, pressure, wind speed, cloudiness, coordinates, and description.
- Reads the API key from the `OPENWEATHER_API_KEY` environment variable.

## Requirements

- C compiler (`clang`) and `make`
- libcs50
- libcurl
- json-c
- OpenWeatherMap API key

## Build

```bash
make
```

## Run

```bash
export OPENWEATHER_API_KEY=your_key_here
./Weather
```

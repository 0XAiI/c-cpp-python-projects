# AiChatBot

A command-line chatbot powered by Groq's Llama 3.3 70B model.

## Features

- Interactive chat in the terminal using the OpenAI-compatible Groq API.
- Keeps the conversation history during the session.
- Prints responses with a small typewriter effect.
- Type `exit` or `quit` to end the session.

## Requirements

- Python 3.13+
- openai
- python-dotenv
- Groq API key

## Setup

```bash
cp .env.example .env
```

Edit `.env` and set `GROQ_API_KEY` to your key.

```bash
pip install openai python-dotenv
```

Or install with uv:

```bash
uv sync
```

## Run

```bash
python main.py
```

# ReviewSentimentAnalyzer

A C++ application for calculating sentiment scores of text reviews based on a word sentiment dictionary.

## Overview

This program analyzes sentiment in customer reviews by:
- Loading a sentiment dictionary from `sentiment.txt` (words with positive/negative scores).
- Processing review files (`review1.txt` to `review8.txt`), formatting lines to 80 characters, splitting words (punctuation separate), and matching sentiments.
- Outputting formatted reviews and original sentiment scores.
- Separates highly positive (>1.5) and negative (<-1.5) words for potential extensions (e.g., updating reviews).

Example outputs are in `reviewsPart1.txt` (original sentiments) and `reviewsPart2.txt` (with hypothetical updates for more positive/negative versions).

## Requirements

- C++ compiler (e.g., g++).
- Standard library support.

## Building and Running

1. Clone the repository:
    git clone https://github.com/mannybuff/ReviewSentimentAnalyzer.git
    cd ReviewSentimentAnalyzer
2. Build:
    g++ -o sentiment_analyzer main.cpp
3. Run:
    ./sentiment_analyzer

Outputs to console; redirect to file if needed (e.g., `./sentiment_analyzer > output.txt`).

## Structure

- **main.cpp**: Core logic for loading data, processing reviews, and printing results.
- **sentiment.txt**: Dictionary of words and sentiment scores.
- **review*.txt**: Input review files.
- **reviewsPart*.txt**: Sample output files.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
#!/usr/bin/python3
"""Module that recursively counts keywords in hot article titles of a subreddit."""
import requests


def print_results(counts, word_list):
    """Print keyword counts sorted by count (desc) then alphabetically (asc)."""
    totals = {}
    for word in counts:
        total = counts[word] * word_list.count(word)
        if total > 0:
            totals[word] = total
    for word, total in sorted(totals.items(), key=lambda x: (-x[1], x[0])):
        print("{}: {}".format(word, total))


def count_words(subreddit, word_list, after=None, counts=None):
    """Query the Reddit API recursively and print a sorted count of keywords.

    Args:
        subreddit: name of the subreddit to query.
        word_list: list of keywords to count (case-insensitive).
        after: pagination token (used internally by recursion).
        counts: dictionary of counts (used internally by recursion).
    """
    if counts is None:
        word_list = [word.lower() for word in word_list]
        counts = {word: 0 for word in word_list}

    url = "https://www.reddit.com/r/{}/hot.json".format(subreddit)
    headers = {"User-Agent": "linux:holberton.count_it:v1.0 (by /u/MrKay)"}
    params = {"limit": 100}
    if after:
        params["after"] = after

    try:
        response = requests.get(url, headers=headers, params=params,
                                allow_redirects=False, timeout=10)
        if response.status_code != 200:
            if after is not None:
                print_results(counts, word_list)
            return
        data = response.json().get("data", {})
    except (requests.RequestException, ValueError):
        if after is not None:
            print_results(counts, word_list)
        return

    for child in data.get("children", []):
        title = child.get("data", {}).get("title", "").lower().split()
        for word in counts:
            counts[word] += title.count(word)

    after = data.get("after")
    if after is None:
        print_results(counts, word_list)
        return
    return count_words(subreddit, word_list, after, counts)

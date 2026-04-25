using System;

namespace ConsoleApp2
{
    public class Podcast : MediaItem
    {
        private string _host;
        private int _episodeNumber;

        public string Host
        {
            get => _host;
            set => _host = value;
        }

        public int EpisodeNumber
        {
            get => _episodeNumber;
            set => _episodeNumber = value;
        }

        public Podcast(string title, string author, int year, string host, int episodeNumber)
            : base(title, author, year)
        {
            _host = host;
            _episodeNumber = episodeNumber;
        }

        public override void PrintInfo()
        {
            base.PrintInfo();
            Console.WriteLine($"Ведущий: {Host}");
            Console.WriteLine($"Номер выпуска: {EpisodeNumber}");
        }

        public override void Play()
        {
            Console.WriteLine($"[PODCAST] Воспроизведение выпуска #{EpisodeNumber} — '{Title}' (ведущий: {Host})");
        }
    }
}
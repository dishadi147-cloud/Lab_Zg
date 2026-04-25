using System;

namespace ConsoleApp2
{
    public class Song : MediaItem
    {
        private string _artist;
        private int _durationSeconds;

        public string Artist
        {
            get => _artist;
            set => _artist = value;
        }

        public int DurationSeconds
        {
            get => _durationSeconds;
            set => _durationSeconds = value;
        }

        public Song(string title, string author, int year, string artist, int durationSeconds)
            : base(title, author, year)
        {
            _artist = artist;
            _durationSeconds = durationSeconds;
        }

        public override void PrintInfo()
        {
            base.PrintInfo();
            Console.WriteLine($"Исполнитель: {Artist}");
            Console.WriteLine($"Длительность (сек): {DurationSeconds}");
        }

        public override void Play()
        {
            Console.WriteLine($"[SONG] Воспроизведение '{Title}' — {Artist} ({DurationSeconds} сек)");
        }
    }
}
using System;

namespace ConsoleApp2
{
    public class Movie : MediaItem
    {
        private string _director;
        private double _rating;

        public string Director
        {
            get => _director;
            set => _director = value;
        }

        public double Rating
        {
            get => _rating;
            set => _rating = value;
        }

        public Movie(string title, string author, int year, string director, double rating)
            : base(title, author, year)
        {
            _director = director;
            _rating = rating;
        }

        public override void PrintInfo()
        {
            base.PrintInfo();
            Console.WriteLine($"Режиссёр: {Director}");
            Console.WriteLine($"Рейтинг: {Rating}");
        }

        public override void Play()
        {
            Console.WriteLine($"[MOVIE] Запуск фильма '{Title}' (реж. {Director}, рейтинг: {Rating})");
        }
    }
}
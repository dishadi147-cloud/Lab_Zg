using System;

namespace ConsoleApp2
{
    public abstract class MediaItem
    {
        private string _title;
        private string _author;
        private int _year;

        public string Title
        {
            get => _title;
            set => _title = value;
        }

        public string Author
        {
            get => _author;
            set => _author = value;
        }

        public int Year
        {
            get => _year;
            set => _year = value;
        }

        public MediaItem(string title, string author, int year)
        {
            _title = title;
            _author = author;
            _year = year;
        }

        public virtual void PrintInfo()
        {
            Console.WriteLine($"Название: {Title}");
            Console.WriteLine($"Автор: {Author}");
            Console.WriteLine($"Год: {Year}");
        }

        public abstract void Play();
    }
}
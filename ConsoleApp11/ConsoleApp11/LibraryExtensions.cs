using System;
using System.Collections.Generic;
using System.Linq;

namespace LibrarySystem
{

    public static class LibraryExtensions
    {

        public static bool IsOverdue(this LibraryItem item, DateTime currentDate)
        {

            DateTime dueDate = item.DateReceived.AddDays(14);


            if (!item.IsAvailable && currentDate > dueDate)
            {
                return true;
            }

            return false;
        }

        public static bool IsOverdue(this LibraryItem item)
        {
            return item.IsOverdue(DateTime.Now);
        }

 
        public static bool IsOverdue(this LibraryItem item, DateTime currentDate, int loanDays)
        {
            DateTime dueDate = item.DateReceived.AddDays(loanDays);

            if (!item.IsAvailable && currentDate > dueDate)
            {
                return true;
            }

            return false;
        }


        public static int CountAvailable(this Library<LibraryItem> library)
        {
            return library.GetAvailableItems().Count;
        }
    }
}
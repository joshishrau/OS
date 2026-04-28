clear
while true
do 
    echo "1.Create 2.Display 3.Insert 4.Search 5.Modify 6.Delete 7.Exit"
    echo -n "Enter Choice: "
    read ch

    case $ch in

    1)
        echo -n "Enter File name: "
        read fname
        if [ -e "$fname" ]; then
            echo "File Already Exists"
        else
            touch "$fname"
            echo "File Created Successfully"
        fi
        ;;

    2)
        echo -n "Enter file name: "
        read fname
        if [ -e "$fname" ]; then
            echo "Content of File:"
            sort -n "$fname"
        else 
            echo "File Does Not Exist"
        fi
        ;;

    3)
        echo -n "Enter File name: "
        read fname
        if [ -e "$fname" ]; then
            echo -n "Enter Roll Number: "
            read Roll

            grep -w "$Roll" "$fname" > /dev/null
            if [ $? -eq 0 ]; then
                echo "Record Already Present"
            else 
                echo -n "Enter Name: "
                read name
                echo "$Roll $name" >> "$fname"
                echo "Record Inserted Successfully"
            fi
        else 
            echo "File Does Not Exist"
        fi
        ;;

    4)
        echo -n "Enter File name: "
        read fname
        if [ -e "$fname" ]; then
            echo -n "Enter Roll number to search: "
            read Roll

            grep -w "$Roll" "$fname"
            if [ $? -ne 0 ]; then
                echo "Record Not Found"
            fi
        else
            echo "File Does Not Exist"
        fi
        ;;

    5)
        echo -n "Enter File name: "
        read fname
        if [ -e "$fname" ]; then
            echo -n "Enter Roll number to modify: "
            read Roll

            grep -w "$Roll" "$fname" > /dev/null
            if [ $? -eq 0 ]; then
                echo -n "Enter New Roll Number: "
                read nroll
                echo -n "Enter New Name: "
                read nname

                grep -w "$nroll" "$fname" > /dev/null
                if [ $? -eq 0 ]; then
                    echo "New Roll Number already exists!"
                else
                    grep -v "$Roll" "$fname" > temp
                    echo "$nroll $nname" >> temp
                    mv temp "$fname"
                    echo "Record Modified Successfully"
                fi
            else 
                echo "Record Not Found"
            fi
        else 
            echo "File Does Not Exist"
        fi
        ;;

    6)
        echo -n "Enter File name: "
        read fname
        if [ -e "$fname" ]; then
            echo -n "Enter Roll number to delete: "
            read Roll

            grep -w "$Roll" "$fname" > /dev/null
            if [ $? -eq 0 ]; then
                grep -v "$Roll" "$fname" > temp
                mv temp "$fname"
                echo "Record Deleted Successfully"
            else 
                echo "Record Does Not Exist"
            fi
        else 
            echo "File Does Not Exist"
        fi
        ;;

    7)
        exit
        ;;

    *)
        echo "Invalid Choice"
        ;;

    esac
done


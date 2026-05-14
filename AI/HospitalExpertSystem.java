import java.util.*;
public class HospitalExpertSystem {

    static Scanner sc = new Scanner(System.in);
    static int general = 0;
    static int cardio = 0;
    static int neuro  = 0;
    static int gastro = 0;

    static void general()
    {
        System.out.println("\n-----General Medicin System-------");
        String ans;
        System.out.print("Fever ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            general +=2;
         }

         System.out.print("Cough ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            general +=2;
         }
         System.out.print("Body Weakness ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            general +=1;
         }
    }

    static void cardio()
    {
        System.out.println("\n-----Cardiology Symptoms-------");
        String ans;
        
        System.out.print("Chest pain ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            cardio+=5;
         }

         System.out.print("Breathing Difficulty ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            cardio+=4;
         }

         System.out.print("UnEven Heartbeat ? (yes/no):");
         ans = sc.next();
         if(ans.equalsIgnoreCase("yes"))
         {
            cardio+=3;
         }

    }

    static void neuro()
    {
        System.out.println("\n-----Neurological Symptoms--------");
        String ans;
        System.out.print("Severe Headache ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            neuro += 3;
        }

        System.out.print("Dizzingness ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            neuro += 2;
        }

        System.out.print("Memory Issues ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            neuro += 3;
        }
    }

    static void gastro()
    {
        System.out.println("\n-----Gastroenterology Symptoms-----");
        String ans;
        System.out.print("Stomach pain ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            gastro += 4;
        }

        System.out.print("Nausea ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            gastro += 2;
        }

        System.out.print("Acidity ? (yes/no):");
        ans = sc.next();
        if(ans.equalsIgnoreCase("yes"))
        {
            gastro += 4;
        }


    }

    static void showResult()
    {
        int total = general + cardio+neuro+gastro;

        if(total == 0)
        {
            System.out.println("\nNo majaor Symptom detected");
            System.out.println("Stay Healthy!!");
            return;
        }

        double gen = (general * 100.00) / total;
        double card = (cardio * 100.00) / total;
        double neu = (neuro * 100.00) / total;
        double gas = (gastro * 100.00) / total;

        int max = Math.max(Math.max(general,cardio),Math.max(neuro,gastro));

        

        System.out.println("\nPrimary Recommended Department(s): ");
        if(max == general)
              System.out.println("-General Medicin");
        if(max == cardio)
              System.out.println("Cardiology Department");
        if(max == neuro)
              System.out.println("Neurological Department");
        if(max == gastro)
              System.out.println("Gastroenterology");

        System.out.println("\nConfidence Level:");
        if(gen > 0)
            System.out.println("General Medicin:"+gen);
        if(card > 0)
            System.out.println("Cardiology:" + card);
        if(gas > 0)
             System.out.println("Gastroenterology:"+gas);
        if(neu > 0)
             System.out.println("Neurological:"+neu);
        
        System.out.println("\n Emergency Alert:");
        boolean emergency = false;

        if(cardio >= 8)
        {
            System.out.println("Critical heart related symptom detected!");
            emergency = true;
        }
        if(neuro >= 6)
        {
            System.out.println("Serious neurological symptoms detected!");
            emergency = true;
        }
        if(gastro > 6)
        {
            System.out.println("Severe digestive symptoms detected!");
            emergency = true;
        }
        if(general > 4 )
        {
            System.out.println("High fever/viral symptoms detected!");
            emergency = true;
        }
        if(!emergency)
        {
             System.out.println("No emergecy symptom detected!");
        }
        
        System.out.println("\nAdvice:");
        System.out.println("- Take proper rest");
        System.out.println("- Drink sufficient fluids");
        System.out.println("- Consult a doctor if symptoms continue");
    }

    public static void main(String[] args)
    {
        System.out.println("----Welcome to Hospital Expert System----");

        general();
        cardio();;
        neuro();
        gastro();
        showResult();
        sc.close();
    }
    
}
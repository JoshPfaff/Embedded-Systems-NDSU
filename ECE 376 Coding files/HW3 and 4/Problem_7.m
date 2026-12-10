% Matlab Code 
minE = 9999 
for a = 1:255    
    for b = 1:255       
        N = 5*a*b + 5*b + 5 + 13;       
        E = abs(9555.66173 - N);      
        if(E < minE)        
            minE = E;     
            A = a;         
            B = b;          
            [A,B,N]       
        end   
    end 
end